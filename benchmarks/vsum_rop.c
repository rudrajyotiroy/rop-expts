#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <dlfcn.h>
#include <link.h>
#include <time.h>
#include <sys/mman.h>

#define SIZE 1024
#define ITERATIONS 100

/*
 * Gadget Offsets for libcrypto.so.3 (OpenSSL 3.0.13 30 Jan 2024)
 * These offsets are for the version found in the experimental environment.
 */
#define OFF_POP_RDI      0x197383
#define OFF_LOAD_RAX_RDI 0x0e3b94
#define OFF_POP_RCX      0x1ab19b
#define OFF_ADD_RCX_EAX  0x216196

uint64_t libcrypto_base = 0;

static int callback(struct dl_phdr_info *info, size_t size, void *data) {
    if (strstr(info->dlpi_name, "libcrypto.so.3")) {
        libcrypto_base = info->dlpi_addr;
        return 1;
    }
    return 0;
}

double get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main() {
    void *handle = dlopen("libcrypto.so.3", RTLD_NOW);
    if (!handle) {
        fprintf(stderr, "Failed to open libcrypto: %s\n", dlerror());
        return 1;
    }

    dl_iterate_phdr(callback, NULL);
    if (libcrypto_base == 0) {
        fprintf(stderr, "Failed to find libcrypto base address\n");
        return 1;
    }

    uint64_t *data = mmap(NULL, SIZE * 8, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    for (int i = 0; i < SIZE; i++) data[i] = i;

    uint32_t *total = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    *total = 0;

    size_t slots_per_iter = 6;
    size_t rop_stack_slots = SIZE * slots_per_iter + 10;
    size_t rop_stack_size = (rop_stack_slots * 8 + 4095) & ~4095;
    uint64_t *rop_stack = mmap(NULL, rop_stack_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    uint64_t pop_rdi = libcrypto_base + OFF_POP_RDI;
    uint64_t load_rax = libcrypto_base + OFF_LOAD_RAX_RDI;
    uint64_t pop_rcx = libcrypto_base + OFF_POP_RCX;
    uint64_t add_rcx = libcrypto_base + OFF_ADD_RCX_EAX;

    int k = 0;
    for (int i = 0; i < SIZE; i++) {
        rop_stack[k++] = pop_rdi;
        rop_stack[k++] = (uint64_t)&data[i];
        rop_stack[k++] = load_rax;
        rop_stack[k++] = pop_rcx;
        rop_stack[k++] = (uint64_t)total;
        rop_stack[k++] = add_rcx;
    }

    void *ret_point;
    asm volatile("lea 1f(%%rip), %0" : "=r"(ret_point));
    rop_stack[k++] = (uint64_t)ret_point;

    printf("Benchmarking ROP Vector Sum (%d iterations of kernel)...\n", ITERATIONS);

    uint64_t saved_rsp;
    double start = get_time();
    for (int j = 0; j < ITERATIONS; j++) {
        asm volatile(
            "mov %%rsp, %0\n\t"
            "mov %1, %%rsp\n\t"
            "ret\n\t"
            "1:\n\t"
            "mov %0, %%rsp\n\t"
            : "=m"(saved_rsp)
            : "r"(rop_stack)
            : "rax", "rcx", "rdx", "rdi", "rsi", "memory"
        );
    }
    double end = get_time();

    printf("ROP Vector Sum Performance:\n");
    printf("  Total time: %f seconds for %d iterations\n", end - start, ITERATIONS);
    printf("  Time per kernel call (size %d): %f microseconds\n", SIZE, (end - start) * 1e6 / ITERATIONS);
    printf("  Time per element: %f nanoseconds\n", (end - start) * 1e9 / (ITERATIONS * SIZE));
    printf("  Final result: %u\n", *total);

    return 0;
}
