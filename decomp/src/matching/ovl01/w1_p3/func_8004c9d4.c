typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 buf0[0x2800];
    u8 buf1[0xA000];
    void *p0;
    void *p1;
} S_8004c9d4;

extern S_8004c9d4 D_800fe288;

void func_8004c9d4(void) {
    s32 i;
    for (i = 8; i != 0; i--) {
    }
    D_800fe288.p0 = &D_800fe288.buf0[0];
    D_800fe288.p1 = &D_800fe288.buf1[0];
}
