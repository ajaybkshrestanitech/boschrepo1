#include <stdio.h>
#include "fc.h"

static int n = 0, fails = 0;
#define CHECK(c) do { n++; if (c) printf("PASS: %s\n", #c); else { fails++; printf("FAIL: %s\n", #c); } } while (0)

int main(int argc, char **argv)
{
    pid_t_ctl p;
    FILE *f;
    pid_init(&p, 1.0f, 0.0f, 0.0f, -5.0f, 5.0f);
    CHECK(pid_update(&p, 10.0f, 8.0f, 0.01f) == 2.0f);      /* P only */
    CHECK(pid_update(&p, 100.0f, 0.0f, 0.01f) == 5.0f);     /* clamped high */
    CHECK(pid_update(&p, -100.0f, 0.0f, 0.01f) == -5.0f);   /* clamped low */

    CHECK(failsafe_check(16800U, 4U) == FS_OK);
    CHECK(failsafe_check(13800U, 4U) == FS_RETURN_HOME);    /* 3450 mV/cell */
    CHECK(failsafe_check(13000U, 4U) == FS_LAND_NOW);       /* 3250 mV/cell */
    CHECK(failsafe_check(16800U, 0U) == FS_LAND_NOW);

    f = fopen(argc > 1 ? argv[1] : "test-results.xml", "w");
    if (f) {
        fprintf(f, "<testsuite name=\"fc\" tests=\"%d\" failures=\"%d\"><testcase name=\"fc_unit_tests\">%s</testcase></testsuite>\n",
                n, fails, fails ? "<failure/>" : "");
        fclose(f);
    }
    printf("%s: %d tests, %d failed\n", fails ? "TESTS FAILED" : "ALL TESTS PASSED", n, fails);
    return fails ? 1 : 0;
}
