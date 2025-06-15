#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <dlfcn.h>

int test_hook_detection() {
    // Step 1: Open libc
    void *handle = dlopen("libc.so.6", RTLD_LAZY);
    if (!handle) return -1;

    // Step 2: Get malloc address from libc
    void *malloc_ptr = dlsym(handle, "malloc");
    dlclose(handle);
    if (!malloc_ptr) return -1;

    // Step 3: Get libc region in memory
    FILE *fp = fopen("/proc/self/maps", "r");
    if (!fp) return -1;

    char line[512];
    uintptr_t lib_start = 0, lib_end = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "libc-") && strstr(line, "r-xp")) {
            sscanf(line, "%lx-%lx", &lib_start, &lib_end);
            break;
        }
    }

    fclose(fp);

    // Step 4: Check if malloc pointer is outside libc
    if ((uintptr_t)malloc_ptr < lib_start || (uintptr_t)malloc_ptr > lib_end) {
        return 1; // Hooked or redirected
    }

    return 0; // Seems normal
}
