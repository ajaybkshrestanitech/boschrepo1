#include "fc.h"

void pid_init(pid_t_ctl *p, float kp, float ki, float kd, float out_min, float out_max)
{
    p->kp = kp; p->ki = ki; p->kd = kd;
    p->integral = 0.0f; p->prev_error = 0.0f;
    p->out_min = out_min; p->out_max = out_max;
}

float pid_update(pid_t_ctl *p, float setpoint, float measured, float dt)
{
    float error = setpoint - measured;
    float deriv = (dt > 0.0f) ? (error - p->prev_error) / dt : 0.0f;
    float out;

    p->integral += error * dt;
    out = p->kp * error + p->ki * p->integral + p->kd * deriv;
    p->prev_error = error;

    if (out > p->out_max) { out = p->out_max; p->integral -= error * dt; }   /* anti-windup */
    if (out < p->out_min) { out = p->out_min; p->integral -= error * dt; }
    return out;
}
