#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/types.h>
#include "../utils/logger.h"

#define THREAD_THRESHOLD 5  // seuil à ajuster selon le bruit de fond

int detect_thread_count_anomaly() {
    DIR *dir = opendir("/proc/self/task");
    if (!dir) return 0;

    int count = 0;
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_DIR && entry->d_name[0] != '.')
            count++;
    }

    closedir(dir);

    return (count > THREAD_THRESHOLD);
}

int test_thread_count_anomaly() {
    return detect_thread_count_anomaly();
}
