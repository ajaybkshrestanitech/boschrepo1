package com.bosch.ebike

/**
 * Estimates remaining eBike range from battery state and assist mode.
 * The market factor comes from the product flavour (BuildConfig.RANGE_FACTOR),
 * so india / europe / oem builds can be tuned without code changes.
 */
enum class AssistMode(val whPerKm: Double) { ECO(6.0), TOUR(9.0), TURBO(14.0) }

class RangeEstimator(private val marketFactor: Double) {

    init {
        require(marketFactor in 0.5..1.5) { "marketFactor out of range: $marketFactor" }
    }

    /** @param batteryWh battery capacity in Wh, @param socPercent state of charge 0..100 */
    fun remainingKm(batteryWh: Double, socPercent: Int, mode: AssistMode): Int {
        require(batteryWh > 0) { "batteryWh must be positive" }
        require(socPercent in 0..100) { "socPercent must be 0..100" }
        val usableWh = batteryWh * socPercent / 100.0 * 0.9      // keep 10 % reserve
        return (usableWh / mode.whPerKm * marketFactor).toInt()
    }

    fun lowBatteryWarning(socPercent: Int): Boolean = socPercent <= 15
}
