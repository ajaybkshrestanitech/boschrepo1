/**
 * @file    brake_ctrl.c
 * @brief   Brake torque control, brake light request and hold functions.
 */
#include "brake_ctrl.h"
#include "oem_config.h"

uint16_t BrkCtrl_TorqueRequest(uint8_t pedal_pct, SnsPlaus_Status_t sensor_status)
{
    uint32_t torque;
    uint8_t  pedal = (pedal_pct > 100U) ? 100U : pedal_pct;

    torque = ((uint32_t)pedal * BRK_MAX_TORQUE_NM) / 100U;

    /* Safe state: limit torque when the pressure sensors are not plausible */
    if ((sensor_status == SNS_FAULT) && (torque > BRK_FALLBACK_TORQUE_NM))
    {
        torque = BRK_FALLBACK_TORQUE_NM;
    }

    return (uint16_t)torque;
}

bool BrkCtrl_BrakeLightRequest(uint16_t decel_cms2)
{
    return (decel_cms2 > BRAKE_LIGHT_DECEL_THRESHOLD_CMS2);
}

bool BrkCtrl_HoldActive(uint16_t speed_kph, bool brake_pedal_pressed)
{
    bool hold = false;

    if (speed_kph == 0U)
    {
#if (FEATURE_HILL_HOLD == 1)
        /* Hill Hold: keep the car still while the driver holds the brake */
        if (brake_pedal_pressed)
        {
            hold = true;
        }
#endif
#if (FEATURE_AUTO_HOLD == 1)
        /* Auto Hold: keep the car still even after the brake is released */
        hold = true;
#endif
    }

    (void)brake_pedal_pressed; /* unused in some variants */
    return hold;
}
