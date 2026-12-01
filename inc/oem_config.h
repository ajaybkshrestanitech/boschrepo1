/**
 * @file    oem_config.h
 * @brief   Compile-time variant configuration (feature toggles per OEM).
 *
 * Select the variant at build time:  make OEM=A   (or B, C)
 * The Makefile passes -DOEM_A / -DOEM_B / -DOEM_C to the compiler.
 */
#ifndef OEM_CONFIG_H
#define OEM_CONFIG_H

#if defined(OEM_A)
    #define OEM_NAME            "OEM A"
    #define FEATURE_HILL_HOLD   (1)
    #define FEATURE_AUTO_HOLD   (0)
#elif defined(OEM_B)
    #define OEM_NAME            "OEM B"
    #define FEATURE_HILL_HOLD   (0)
    #define FEATURE_AUTO_HOLD   (1)
#elif defined(OEM_C)
    #define OEM_NAME            "OEM C"
    #define FEATURE_HILL_HOLD   (1)
    #define FEATURE_AUTO_HOLD   (1)
#else
    #error "No OEM variant selected. Build with: make OEM=A (or B, C)"
#endif

#endif /* OEM_CONFIG_H */
