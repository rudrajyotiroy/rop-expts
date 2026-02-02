#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>

#define ITERATIONS 1000
#define SIZE 1024

void gemv(const float *A, const float *x, float *y, int n) {
    for (int i = 0; i < n; i++) {
        float sum = 0;
        for (int j = 0; j < n; j++) {
            sum += A[i * n + j] * x[j];
        }
        y[i] = sum;
    }
}

float dot_product(const float *a, const float *b, int n) {
    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }
    return sum;
}

void xtea_encrypt(uint32_t num_rounds, uint32_t v[2], uint32_t const k[4]) {
    uint32_t v0 = v[0], v1 = v[1], sum = 0, delta = 0x9E3779B9;
    for (uint32_t i = 0; i < num_rounds; i++) {
        v0 += (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + k[sum & 3]);
        sum += delta;
        v1 += (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + k[(sum >> 11) & 3]);
    }
    v[0] = v0; v[1] = v1;
}

double get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main() {
    float *A = malloc(SIZE * SIZE * sizeof(float));
    float *x = malloc(SIZE * sizeof(float));
    float *y = malloc(SIZE * sizeof(float));
    float *a = malloc(SIZE * sizeof(float));
    float *b = malloc(SIZE * sizeof(float));
    float total_dot = 0;
    uint32_t v[2] = {0x12345678, 0x9ABCDEF0};
    uint32_t k[4] = {0xDEADBEEF, 0xCAFEBABE, 0x8BADF00D, 0x1BADB002};

    for (int i = 0; i < SIZE * SIZE; i++) A[i] = (float)i / (SIZE * SIZE);
    for (int i = 0; i < SIZE; i++) x[i] = a[i] = b[i] = (float)i / SIZE;

    double start, end;

    // GEMV
    start = get_time();
    for (int i = 0; i < ITERATIONS; i++) gemv(A, x, y, SIZE);
    end = get_time();
    printf("GEMV: %f seconds (last element: %f)\n", end - start, y[SIZE-1]);

    // Dot Product
    start = get_time();
    for (int i = 0; i < ITERATIONS * 1000; i++) {
        total_dot += dot_product(a, b, SIZE);
        a[0] += 0.0001f; // prevent optimization
    }
    end = get_time();
    printf("Dot Product: %f seconds (total: %f)\n", end - start, total_dot);

    // XTEA
    start = get_time();
    for (int i = 0; i < ITERATIONS * 10000; i++) {
        xtea_encrypt(32, v, k);
    }
    end = get_time();
    printf("XTEA: %f seconds (v0: %u)\n", end - start, v[0]);

    free(A); free(x); free(y); free(a); free(b);
    return 0;
}
