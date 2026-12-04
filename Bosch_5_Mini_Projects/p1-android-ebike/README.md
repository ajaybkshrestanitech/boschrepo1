# P1 – Bosch eBike companion app (Android) – multi-flavour CI
1. Android Studio → New Project → Empty Views Activity → package `com.bosch.ebike`, Kotlin DSL.
2. Copy `RangeEstimator.kt` and `RangeEstimatorTest.kt` into the same packages.
3. Merge `app/build.gradle.kts.snippet` into `app/build.gradle.kts`.
4. Push the whole project (including `gradlew`, `gradle/wrapper/`) + `azure-pipelines.yml`.
5. Azure DevOps: Library → Secure files → upload `bosch-ebike-release.jks`; Library → Variable group `android-signing`.
