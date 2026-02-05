CC=gcc
CFLAGS_NATIVE=-O3 -march=native
CFLAGS_ROP=-O0 -mno-red-zone

all: vsum_native vsum_rop memcpy_native memcpy_rop

vsum_native: vsum_native.c
	$(CC) $(CFLAGS_NATIVE) vsum_native.c -o vsum_native

vsum_rop: vsum_rop.c
	$(CC) $(CFLAGS_ROP) vsum_rop.c -o vsum_rop -ldl

memcpy_native: memcpy_native.c
	$(CC) $(CFLAGS_NATIVE) memcpy_native.c -o memcpy_native

memcpy_rop: memcpy_rop.c
	$(CC) $(CFLAGS_ROP) memcpy_rop.c -o memcpy_rop -ldl

clean:
	rm -f vsum_native vsum_rop memcpy_native memcpy_rop
