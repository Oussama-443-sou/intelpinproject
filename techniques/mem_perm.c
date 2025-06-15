#include <stdio.h>
#include <string.h>

int test_mem_perm() {
    FILE *fp = fopen("/proc/self/maps", "r");
    if (!fp) return -1;

    char line[512];
    while (fgets(line, sizeof(line), fp)) {
        // Look for 'rwx' executable writable regions
        if (strstr(line, "rwxp")) {
            // Bonus: look for suspicious origin
            if (strstr(line, "anon") || strstr(line, "pin") || strstr(line, "jit") || strstr(line, "codecache")) {
                fclose(fp);
                return 1; // Suspicious RWX region found
            }
        }
    }

    fclose(fp);
    return 0; // No RWX mappings
}
