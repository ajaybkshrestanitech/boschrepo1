/**
 * @file    brake_ctrl.h
 * @brief   Brake torque control, brake light request and hold functions.
 */
#ifndef BRAKE_CTRL_H
#define BRAKE_CTRL_H

#include <stdbool.h>
#include <stdint.h>
#include "sensor_plaus.h"

#define BRK_MAX_TORQUE_NM                 (3000U)  /* full braking torque           */
#define BRK_FALLBACK_TORQUE_NM            (1500U)  /* limited torque in fault mode  */
#define BRAKE_LIGHT_DECEL_THRESHOLD_CMS2  (300U)   /* 3 m/s^2 expressed in cm/s^2   */

uint16_t BrkCtrl_TorqueRequest(uint8_t pedal_pct, SnsPlaus_Status_t sensor_status);
bool     BrkCtrl_BrakeLightRequest(uint16_t decel_cms2);
bool     BrkCtrl_HoldActive(uint16_t speed_kph, bool brake_pedal_pressed);

#endif /* BRAKE_CTRL_H */
