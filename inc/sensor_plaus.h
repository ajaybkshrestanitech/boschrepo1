/**
 * @file    sensor_plaus.h
 * @brief   Brake pressure sensor plausibility monitor.
 *
 * Two redundant pressure sensors are compared every cycle. If they differ
 * by more than PLAUS_DEVIATION_PCT for at least PLAUS_TIMEOUT_MS, a fault
 * is latched (requirement SYS-REQ-12).
 */
#ifndef SENSOR_PLAUS_H
#define SENSOR_PLAUS_H

#include <stdint.h>

#define PLAUS_DEVIATION_PCT   (10U)    /* allowed difference between sensors, %  */
#define PLAUS_TIMEOUT_MS      (200U)   /* fault confirmation time, ms (SYS-REQ-12) */

typedef enum
{
    SNS_OK = 0,         /* sensors agree                          */
    SNS_DEBOUNCING,     /* mismatch seen, waiting for timeout     */
    SNS_FAULT           /* mismatch confirmed, fault is latched   */
} SnsPlaus_Status_t;

void              SnsPlaus_Init(void);
SnsPlaus_Status_t SnsPlaus_Check(uint16_t p1_kpa, uint16_t p2_kpa, uint32_t now_ms);

#endif /* SENSOR_PLAUS_H */
