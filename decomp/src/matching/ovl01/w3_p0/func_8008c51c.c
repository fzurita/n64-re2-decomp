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
    u8 f0;
    u8 pad[3];
} Entry4;

typedef struct {
    u8 pad[0x21818];
    Entry4 arr[32];
} S_800c76b0;

typedef struct {
    u8 pad[0x1488];
    u8 f1488;
} S_800e76b0;

extern S_800c76b0 D_800c76b0;
extern S_800e76b0 D_800e76b0;

u32 func_8008c51c(s32 arg0) {
    u32 i = 0;

    do {
        if (D_800c76b0.arr[i].f0 == arg0) {
            return i;
        }
        i++;
    } while (i < D_800e76b0.f1488);
    return -1U;
}
