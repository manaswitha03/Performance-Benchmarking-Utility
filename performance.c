#include <stdio.h>
#include <stdint.h>

// This function calls the RDTSC instruction to get the current clock cycle count
uint64_t read_tsc() {
    unsigned int lo, hi;
    // 'rdtsc' returns a 64-bit value split across EDX:EAX
    __asm__ __volatile__ ("rdtsc" : "=a" (lo), "=d" (hi));
    return ((uint64_t)hi << 32) | lo;
}

int main() {
    uint64_t start, end;
    volatile int i; // 'volatile' prevents the compiler from optimizing the loop away

    printf("--- Performance Benchmarking ---\n");

    // 1. Capture the start time
    start = read_tsc();

    // 2. The code we want to measure (A simple loop to 1 million)
    for (i = 0; i < 1000000; i++) {
        // Do nothing, just counting
    }

    // 3. Capture the end time
    end = read_tsc();

    printf("Loop took: %llu clock cycles\n", (end - start));
    printf("Note: On a 3GHz CPU, 3000 cycles = 1 microsecond.\n");

    return 0;
}