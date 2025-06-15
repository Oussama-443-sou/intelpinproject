#include <stdio.h>
#include <stdint.h>

int test_bad_emulation() {
    uint32_t eax = 0x13371337; // Rare/undefined leaf
    uint32_t ebx, ecx, edx;

    // Inline asm to run cpuid
    __asm__ volatile (
        "cpuid"
        : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx)
        : "a"(eax)
    );

    // Check if result is all zero (or clearly invalid)
    if (eax == 0 && ebx == 0 && ecx == 0 && edx == 0) {
        return 1; // PIN likely filtered or altered result
    }

    return 0; // Looks like native execution
}
