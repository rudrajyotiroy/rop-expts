#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <stdlib.h>

#define SIZE 1024
#define ITERATIONS 1000000

uint32_t vector_sum(uint32_t *data, int n) {
    uint32_t sum = 0;
    for (int i = 0; i < n; i++) {
        sum += data[i];
    }
    return sum;
}

double get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main() {
    uint32_t *data = malloc(SIZE * sizeof(uint32_t));
    for (int i = 0; i < SIZE; i++) data[i] = i;

    double start = get_time();
    uint32_t total = 0;
    for (int i = 0; i < ITERATIONS; i++) {
        total += vector_sum(data, SIZE);
    }
    double end = get_time();

    printf("Vector Sum Native: %f seconds for %d iterations of size %d\n", end - start, ITERATIONS, SIZE);
    printf("Result: %u\n", total);
    printf("Time per kernel call: %f nanoseconds\n", (end - start) * 1e9 / ITERATIONS);
    printf("Time per element: %f nanoseconds\n", (end - start) * 1e9 / (ITERATIONS * SIZE));

    free(data);
    return 0;
}
