#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

#define SIZE 1024
#define ITERATIONS 1000000

double get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main() {
    uint64_t *src = malloc(SIZE * 8);
    uint64_t *dst = malloc(SIZE * 8);
    for (int i = 0; i < SIZE; i++) src[i] = i;

    double start = get_time();
    for (int i = 0; i < ITERATIONS; i++) {
        memcpy(dst, src, SIZE * 8);
    }
    double end = get_time();

    printf("Memcpy Native: %f seconds for %d iterations of size %d bytes\n", end - start, ITERATIONS, SIZE * 8);
    printf("Time per iteration: %f nanoseconds\n", (end - start) * 1e9 / ITERATIONS);
    printf("Time per 8-byte move: %f nanoseconds\n", (end - start) * 1e9 / (ITERATIONS * SIZE));
    printf("Result: dst[SIZE-1]=%lu\n", dst[SIZE-1]);

    free(src);
    free(dst);
    return 0;
}
