/* SITL flight test: take off to 10 m, hover, then battery failsafe forces landing. */
#include <stdio.h>
#include "fc.h"

int main(void)
{
    pid_t_ctl alt;
    float z = 0.0f, vz = 0.0f, t = 0.0f;
    const float dt = 0.01f, g = 9.81f, mass = 1.5f, target = 10.0f;
    uint16_t battery_mv = 16800U;              /* 4S full */
    int reached = 0, landed = 0;
    float max_err_hover = 0.0f, t_reached = 0.0f;

    pid_init(&alt, 3.0f, 0.5f, 2.5f, -12.0f, 12.0f);   /* correction around hover thrust, N */
    printf("SITL on %s\n", fc_board_name());

    for (int i = 0; i < 6000; i++) {           /* 60 s */
        float setpoint = target;
        failsafe_t fs = failsafe_check(battery_mv, 4U);
        if (fs == FS_LAND_NOW) { setpoint = 0.0f; }

        float thrust = mass * g + pid_update(&alt, setpoint, z, dt);   /* feed-forward hover thrust */
        float az = thrust / mass - g;
        vz += az * dt;
        z  += vz * dt;
        if (z < 0.0f) { z = 0.0f; vz = 0.0f; }
        t += dt;
        battery_mv = (uint16_t)(battery_mv - 1U);  /* simple drain: ~1 mV per step */

        if (!reached && z > target - 0.5f && z < target + 0.5f) {
            reached = 1; t_reached = t; printf("t=%5.2fs reached %.2f m\n", t, z);
        }
        if (reached && fs == FS_OK && t > t_reached + 5.0f && t < t_reached + 15.0f) {   /* settled hover window */
            float e = (z > target) ? z - target : target - z;
            if (e > max_err_hover) { max_err_hover = e; }
        }
        if (fs == FS_LAND_NOW && z < 0.05f && !landed) {
            landed = 1; printf("t=%5.2fs failsafe landing complete (battery %u mV)\n", t, battery_mv);
        }
    }
    printf("max hover error (10 s window after settling): %.3f m\n", max_err_hover);

    if (!reached)            { printf("FAIL: never reached target altitude\n"); return 1; }
    if (max_err_hover > 0.3f) { printf("FAIL: hover not stable\n"); return 1; }
    if (!landed)             { printf("FAIL: failsafe did not land the drone\n"); return 1; }
    printf("SITL FLIGHT TEST PASSED\n");
    return 0;
}
