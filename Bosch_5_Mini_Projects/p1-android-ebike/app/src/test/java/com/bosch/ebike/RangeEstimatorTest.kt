package com.bosch.ebike

import org.junit.Assert.assertEquals
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test

class RangeEstimatorTest {

    private val estimator = RangeEstimator(marketFactor = 1.0)

    @Test fun ecoModeOnFullBattery() =
        assertEquals(75, estimator.remainingKm(500.0, 100, AssistMode.ECO))

    @Test fun turboUsesMoreEnergy() =
        assertTrue(estimator.remainingKm(500.0, 100, AssistMode.TURBO) <
                   estimator.remainingKm(500.0, 100, AssistMode.ECO))

    @Test fun emptyBatteryGivesZero() =
        assertEquals(0, estimator.remainingKm(500.0, 0, AssistMode.TOUR))

    @Test fun marketFactorScalesRange() =
        assertEquals(60, RangeEstimator(0.8).remainingKm(500.0, 100, AssistMode.ECO))

    @Test fun lowBatteryWarningAt15Percent() {
        assertTrue(estimator.lowBatteryWarning(15))
        assertFalse(estimator.lowBatteryWarning(16))
    }

    @Test(expected = IllegalArgumentException::class)
    fun invalidSocRejected() { estimator.remainingKm(500.0, 120, AssistMode.ECO) }

    @Test fun buildConfigFactorIsValid() {
        // Runs once per flavour - proves every flavour ships a sane factor
        RangeEstimator(BuildConfig.RANGE_FACTOR)
    }
}
