#include <stdio.h>
#include <string.h>
#include "../utils/logger.h"




int detect_shared_lib_injection() {
    FILE *maps = fopen("/proc/self/maps", "r");
    if (!maps) {
        log_result("Shared Library Injection", 0); // fail-safe
        return 0;
    }

    char line[512];
    int detected = 0;

    while (fgets(line, sizeof(line), maps)) {
        if (strstr(line, ".so")) {
            if (strstr(line, "/tmp/") || strstr(line, "/home/") || strstr(line, "pin") || strstr(line, "tool")) {
                detected = 1;
                break;
            }
        }
    }

    fclose(maps);
    return detected;
}

int test_shared_lib_injection() {
    return detect_shared_lib_injection();
}
