#include <stdio.h>
#include "sensor_node.h"

void filter_init(temp_filter_t *f)
{
    uint8_t i;
    for (i = 0U; i < FILTER_LEN; i++) { f->samples[i] = 0; }
    f->count = 0U; f->next = 0U;
}

int16_t filter_add(temp_filter_t *f, int16_t sample)
{
    int32_t sum = 0;
    uint8_t i;
    f->samples[f->next] = sample;
    f->next = (uint8_t)((f->next + 1U) % FILTER_LEN);
    if (f->count < FILTER_LEN) { f->count++; }
    for (i = 0U; i < f->count; i++) { sum += f->samples[i]; }
    return (int16_t)(sum / f->count);
}

bool co2_alarm(uint16_t co2_ppm)
{
    return co2_ppm > 1200U;
}

int encode_payload(char *buf, size_t len, const char *node, const char *room,
                   int16_t temp_x10, uint16_t co2_ppm)
{
    int whole = temp_x10 / 10;
    int frac  = (temp_x10 < 0 ? -temp_x10 : temp_x10) % 10;
    int n = snprintf(buf, len,
                     "{\"node\":\"%s\",\"room\":\"%s\",\"temp\":%s%d.%d,\"co2\":%u,\"alarm\":%s}",
                     node, room, (temp_x10 < 0 && whole == 0) ? "-" : "", whole, frac,
                     (unsigned)co2_ppm, co2_alarm(co2_ppm) ? "true" : "false");
    return (n < 0 || (size_t)n >= len) ? -1 : n;
}
