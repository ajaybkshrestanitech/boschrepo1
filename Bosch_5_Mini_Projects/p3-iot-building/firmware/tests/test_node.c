#include <stdio.h>
#include <string.h>
#include "sensor_node.h"

static int n = 0, fails = 0;
#define CHECK(c) do { n++; if (c) printf("PASS: %s\n", #c); else { fails++; printf("FAIL: %s\n", #c); } } while (0)

int main(int argc, char **argv)
{
    temp_filter_t f;
    char buf[128];
    FILE *x;
    filter_init(&f);
    CHECK(filter_add(&f, 200) == 200);
    CHECK(filter_add(&f, 220) == 210);
    filter_add(&f, 240); filter_add(&f, 260);
    CHECK(filter_add(&f, 280) == 250);                  /* oldest sample dropped */
    CHECK(co2_alarm(1200U) == false);
    CHECK(co2_alarm(1201U) == true);
    CHECK(encode_payload(buf, sizeof buf, "n1", "B2-101", 234, 650U) > 0);
    CHECK(strcmp(buf, "{\"node\":\"n1\",\"room\":\"B2-101\",\"temp\":23.4,\"co2\":650,\"alarm\":false}") == 0);
    CHECK(encode_payload(buf, 10, "n1", "B2-101", 234, 650U) == -1);   /* buffer too small */
    encode_payload(buf, sizeof buf, "n1", "lab", -5, 1300U);
    CHECK(strstr(buf, "\"temp\":-0.5") != NULL);
    x = fopen(argc > 1 ? argv[1] : "test-results.xml", "w");
    if (x) { fprintf(x, "<testsuite name=\"sensor_node\" tests=\"%d\" failures=\"%d\"><testcase name=\"node\">%s</testcase></testsuite>\n", n, fails, fails ? "<failure/>" : ""); fclose(x); }
    printf("%s: %d tests, %d failed\n", fails ? "TESTS FAILED" : "ALL TESTS PASSED", n, fails);
    return fails ? 1 : 0;
}
