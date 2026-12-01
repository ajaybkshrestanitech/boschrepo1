/**
 * @file    test_sensor_plaus.c
 * @brief   Minimal unit tests (no framework needed). Run with: make test
 */
#include <stdio.h>
#include "sensor_plaus.h" 
#include "brake_ctrl.h"

static int g_failures = 0;

#define CHECK(cond, name)                                       \
    do {                                                        \
        if (cond) { printf("PASS  %s\n", name); }               \
        else      { printf("FAIL  %s\n", name); g_failures++; } \
    } while (0)

static void test_sensors_agree(void)
{
    SnsPlaus_Init();
    CHECK(SnsPlaus_Check(5000U, 5100U, 0U) == SNS_OK, "sensors within 10% -> OK");
}

static void test_short_mismatch_is_debounced(void)
{
    SnsPlaus_Init();
    (void)SnsPlaus_Check(5000U, 4000U, 0U);
    CHECK(SnsPlaus_Check(5000U, 4000U, 199U) == SNS_DEBOUNCING, "mismatch < timeout -> DEBOUNCING");
}

static void test_long_mismatch_is_fault(void)
{
    SnsPlaus_Init();
    (void)SnsPlaus_Check(5000U, 4000U, 0U);
    CHECK(SnsPlaus_Check(5000U, 4000U, PLAUS_TIMEOUT_MS) == SNS_FAULT, "mismatch >= timeout -> FAULT");
}

static void test_fault_is_latched(void)
{
    SnsPlaus_Init();
    (void)SnsPlaus_Check(5000U, 4000U, 0U);
    (void)SnsPlaus_Check(5000U, 4000U, 300U);
    CHECK(SnsPlaus_Check(5000U, 5000U, 400U) == SNS_FAULT, "fault stays latched after recovery");
}

static void test_mismatch_recovers_before_timeout(void)
{
    SnsPlaus_Init();
    (void)SnsPlaus_Check(5000U, 4000U, 0U);
    (void)SnsPlaus_Check(5000U, 5000U, 100U);
    CHECK(SnsPlaus_Check(5000U, 4000U, 250U) == SNS_DEBOUNCING, "timer restarts after recovery");
}

static void test_torque_limited_in_fault(void)
{
    CHECK(BrkCtrl_TorqueRequest(100U, SNS_OK) == BRK_MAX_TORQUE_NM, "full pedal, OK -> max torque");
    CHECK(BrkCtrl_TorqueRequest(100U, SNS_FAULT) == BRK_FALLBACK_TORQUE_NM, "full pedal, FAULT -> limited torque");
    CHECK(BrkCtrl_TorqueRequest(150U, SNS_OK) == BRK_MAX_TORQUE_NM, "pedal > 100% is clamped");
}

static void test_brake_light(void)
{
    CHECK(BrkCtrl_BrakeLightRequest(300U) == false, "brake light OFF at exactly 3 m/s2");
    CHECK(BrkCtrl_BrakeLightRequest(301U) == true,  "brake light ON above 3 m/s2");
}

int main(void)
{
    test_sensors_agree();
    test_short_mismatch_is_debounced();
    test_long_mismatch_is_fault();
    test_fault_is_latched();
    test_mismatch_recovers_before_timeout();
    test_torque_limited_in_fault();
    test_brake_light();

    printf("\n%s: %d failure(s)\n", (g_failures == 0) ? "ALL TESTS PASSED" : "TESTS FAILED", g_failures);
    return (g_failures == 0) ? 0 : 1;
}
