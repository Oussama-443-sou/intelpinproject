#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int test_instr_ptr_region() {
    void *rip = &&check_here;
    char line[512];

    FILE *fp = fopen("/proc/self/maps", "r");
    if (!fp) return -1;

    while (fgets(line, sizeof(line), fp)) {
        unsigned long start, end;
        if (sscanf(line, "%lx-%lx", &start, &end) == 2) {
            if ((unsigned long)rip >= start && (unsigned long)rip < end) {
                // We're in this region
                if (strstr(line, "anon") || strstr(line, "pin") || strstr(line, "jit") || strstr(line, "codecache") || strchr(line, '/')) {
                    fclose(fp);
                    return 1; // Suspicious region
                }
            }
        }
    }

    fclose(fp);
    return 0; // RIP in expected region
check_here:
    return 0;
}
