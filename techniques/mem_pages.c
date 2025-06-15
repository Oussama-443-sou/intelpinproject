#include <stdio.h>
#include <string.h>

int test_mem_pages() {
    FILE *fp = fopen("/proc/self/maps", "r");
    if (!fp) return -1;

    char line[512];
    int region_count = 0;
    int rwx_count = 0;

    while (fgets(line, sizeof(line), fp)) {
        region_count++;
        if (strstr(line, "rwxp")) rwx_count++;
    }

    fclose(fp);

    // Thresholds based on testing under native vs PIN
    if (region_count > 20 || rwx_count > 10) {
        return 1; // Suspiciously large memory map
    }

    return 0;
}
