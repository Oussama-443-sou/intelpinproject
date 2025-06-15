#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include "../utils/logger.h"

#define ITERATIONS 1000000000
#define DELAY_THRESHOLD_NS 1500000ULL  // 1.5 ms

__thread int tls_var;

static uint64_t get_time_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + ts.tv_nsec;
}

int detect_tls_delay() {
    uint64_t start = get_time_ns();
    for (int i = 0; i < ITERATIONS; i++) {
        tls_var++;
    }
    uint64_t end = get_time_ns();

    uint64_t duration = end - start;

    int detected = duration > DELAY_THRESHOLD_NS;

    return detected;
}

int test_tls_delay() {
    return detect_tls_delay();
}
