#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h>
#include <stdint.h>
#include "../utils/logger.h"

#define SAMPLE_COUNT 1000
#define BASELINE_US 220
#define SPIKE_THRESHOLD_US 400
#define SPIKE_COUNT_THRESHOLD 30

static void *busy_thread(void *arg) {
    (void)arg;
    while (1) {
        asm volatile("" ::: "memory");
        pthread_testcancel();  
    }
    return NULL;
}
static uint64_t get_time_us() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000000ULL + tv.tv_usec;
}

int detect_timing_discrepancy() {
    pthread_t tid;
    pthread_create(&tid, NULL, busy_thread, NULL);
    usleep(1000); // allow thread to start

    int spike_count = 0;

    for (int i = 0; i < SAMPLE_COUNT; i++) {
        uint64_t start = get_time_us();
        usleep(100);
        uint64_t end = get_time_us();
        uint64_t diff = end - start;

        if (diff > SPIKE_THRESHOLD_US) {
            spike_count++;
        }
    }

    pthread_cancel(tid);
    pthread_join(tid, NULL);

    if (spike_count > SPIKE_COUNT_THRESHOLD) {
        return 1;
    } else {
        return 0;
    }
}

int test_timing_discrepancy() {
    return detect_timing_discrepancy();
}