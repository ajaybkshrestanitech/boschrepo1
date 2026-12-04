#ifndef FC_H
#define FC_H
#include <stdint.h>
#include <stdbool.h>

/* ---- PID controller (fixed-point friendly float version) ---- */
typedef struct {
    float kp, ki, kd;
    float integral, prev_error;
    float out_min, out_max;
} pid_t_ctl;

void  pid_init(pid_t_ctl *p, float kp, float ki, float kd, float out_min, float out_max);
float pid_update(pid_t_ctl *p, float setpoint, float measured, float dt);

/* ---- Battery failsafe ---- */
typedef enum { FS_OK = 0, FS_RETURN_HOME = 1, FS_LAND_NOW = 2 } failsafe_t;
failsafe_t failsafe_check(uint16_t battery_mv, uint8_t cells);

/* ---- Board identity (set by the build target) ---- */
const char *fc_board_name(void);
#endif
