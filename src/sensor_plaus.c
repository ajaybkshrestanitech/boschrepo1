/**
 * @file    sensor_plaus.c
 * @brief   Brake pressure sensor plausibility monitor (see sensor_plaus.h).
 */
#include "sensor_plaus.h"

static uint32_t s_mismatch_start_ms;
static uint8_t  s_mismatch_active;
static uint8_t  s_fault_latched;

void SnsPlaus_Init(void)
{
    s_mismatch_start_ms = 0U;
    s_mismatch_active   = 0U;
    s_fault_latched     = 0U;
}

SnsPlaus_Status_t SnsPlaus_Check(uint16_t p1_kpa, uint16_t p2_kpa, uint32_t now_ms)
{
    SnsPlaus_Status_t status;
    uint32_t hi;
    uint32_t lo;
    uint8_t  mismatch;

    if (s_fault_latched != 0U)
    {
        return SNS_FAULT;
    }

    hi = (p1_kpa > p2_kpa) ? (uint32_t)p1_kpa : (uint32_t)p2_kpa;
    lo = (p1_kpa > p2_kpa) ? (uint32_t)p2_kpa : (uint32_t)p1_kpa;

    /* (hi - lo) / hi > 10 %  rewritten without division: (hi - lo) * 100 > hi * 10 */
    mismatch = (((hi - lo) * 100U) > (hi * PLAUS_DEVIATION_PCT)) ? 1U : 0U;

    if (mismatch == 0U)
    {
        s_mismatch_active = 0U;
        status = SNS_OK;
    }
    else
    {
        if (s_mismatch_active == 0U)
        {
            s_mismatch_active   = 1U;
            s_mismatch_start_ms = now_ms;
        }

        /* unsigned subtraction handles tick-counter wrap-around */
        if ((now_ms - s_mismatch_start_ms) >= PLAUS_TIMEOUT_MS)
        {
            s_fault_latched = 1U;
            status = SNS_FAULT;
        }
        else
        {
            status = SNS_DEBOUNCING;
        }
    }

    return status;
}
