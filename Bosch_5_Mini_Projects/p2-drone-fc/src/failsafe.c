#include "fc.h"

/* Per-cell thresholds for a LiPo pack */
#define CELL_RTH_MV   3500U   /* return to home */
#define CELL_LAND_MV  3300U   /* land immediately */

failsafe_t failsafe_check(uint16_t battery_mv, uint8_t cells)
{
    uint32_t per_cell;
    if (cells == 0U) { return FS_LAND_NOW; }
    per_cell = (uint32_t)battery_mv / cells;
    if (per_cell < CELL_LAND_MV) { return FS_LAND_NOW; }
    if (per_cell < CELL_RTH_MV)  { return FS_RETURN_HOME; }
    return FS_OK;
}

const char *fc_board_name(void)
{
#if defined(FC_V6)
    return "FC board v6 (Cortex-M7)";
#elif defined(FC_V5)
    return "FC board v5 (Cortex-M4)";
#else
    return "SITL (host simulation)";
#endif
}
