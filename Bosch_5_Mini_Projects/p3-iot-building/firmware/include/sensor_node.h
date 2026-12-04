#ifndef SENSOR_NODE_H
#define SENSOR_NODE_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define FILTER_LEN 4U

typedef struct {
    int16_t samples[FILTER_LEN];   /* temperature in 0.1 degC */
    uint8_t count, next;
} temp_filter_t;

void    filter_init(temp_filter_t *f);
int16_t filter_add(temp_filter_t *f, int16_t sample);       /* returns moving average */
bool    co2_alarm(uint16_t co2_ppm);                         /* true above 1200 ppm */
/* Builds {"node":"..","room":"..","temp":23.4,"co2":650,"alarm":false} - returns length or -1 */
int     encode_payload(char *buf, size_t len, const char *node, const char *room,
                       int16_t temp_x10, uint16_t co2_ppm);
#endif
