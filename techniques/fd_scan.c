#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "../utils/logger.h"

int detect_suspicious_fds() {
    DIR *dir = opendir("/proc/self/fd");
    if (!dir) {
        return 0;  // fail-safe
    }

    struct dirent *entry;
    char path[512];
    char target[512];
    int detected = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.')
            continue;

        snprintf(path, sizeof(path), "/proc/self/fd/%s", entry->d_name);
        ssize_t len = readlink(path, target, sizeof(target) - 1);
        if (len != -1) {
            target[len] = '\0';
            if (strstr(target, "pin") || strstr(target, "/tmp/") || strstr(target, "pipe:")) {
                detected = 1;
                break;
            }
        }
    }

    closedir(dir);
    return detected;
}

int test_suspicious_fds() {
    return detect_suspicious_fds();
}
