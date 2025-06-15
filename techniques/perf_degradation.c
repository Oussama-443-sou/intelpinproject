#define _POSIX_C_SOURCE 199309L
#include <time.h>
#include <unistd.h>  // getpid
#include <stdint.h>
#include <time.h>


#define ITERATIONS 10000000  // 10 million

int test_perf_degradation() {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (volatile int i = 0; i < ITERATIONS; i++) {
        getpid(); // very fast syscall in native
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    // Convert to milliseconds
    uint64_t elapsed_ms = (end.tv_sec - start.tv_sec) * 1000 +
                          (end.tv_nsec - start.tv_nsec) / 1000000;

    // If it took more than 200 ms, assume degraded
    return (elapsed_ms > 200) ? 1 : 0;
}
