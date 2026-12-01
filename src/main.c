/**
 * @file    main.c
 * @brief   Host simulation of the brake ECU (runs on a PC, no hardware needed).
 */
#include <stdio.h>
#include "brake_ctrl.h"
#include "oem_config.h"

static const char *status_text(SnsPlaus_Status_t s)
{
    const char *text;
    switch (s)
    {
        case SNS_OK:         text = "OK";         break;
        case SNS_DEBOUNCING: text = "DEBOUNCING"; break;
        case SNS_FAULT:      text = "FAULT";      break;
        default:             text = "UNKNOWN";    break;
    }
    return text;
}

int main(void)
{
    /* time(ms), sensor1(kPa), sensor2(kPa), pedal(%) */
    const uint32_t steps[][4] = {
        {   0U, 5000U, 5050U, 40U },
        {  50U, 5000U, 4000U, 60U },   /* sensors start to disagree */
        { 150U, 5000U, 4000U, 80U },
        { 260U, 5000U, 4000U, 90U },   /* > 200 ms: fault confirmed */
        { 300U, 5000U, 5000U, 90U }    /* fault stays latched       */
    };
    uint32_t i;

    printf("Brake ECU simulation - variant: %s\n", OEM_NAME);
    printf("%-8s %-8s %-8s %-6s %-11s %s\n", "t(ms)", "p1", "p2", "pedal", "sensor", "torque(Nm)");

    SnsPlaus_Init();
    for (i = 0U; i < (sizeof(steps) / sizeof(steps[0])); i++)
    {
        SnsPlaus_Status_t st = SnsPlaus_Check((uint16_t)steps[i][1], (uint16_t)steps[i][2], steps[i][0]);
        uint16_t torque = BrkCtrl_TorqueRequest((uint8_t)steps[i][3], st);
        printf("%-8u %-8u %-8u %-6u %-11s %u\n",
               (unsigned)steps[i][0], (unsigned)steps[i][1], (unsigned)steps[i][2],
               (unsigned)steps[i][3], status_text(st), (unsigned)torque);
    }

    printf("Brake light at 3.5 m/s2 : %s\n", BrkCtrl_BrakeLightRequest(350U) ? "ON" : "OFF");
    printf("Hold at standstill, brake released : %s\n", BrkCtrl_HoldActive(0U, false) ? "ACTIVE" : "OFF");
    return 0;
}
