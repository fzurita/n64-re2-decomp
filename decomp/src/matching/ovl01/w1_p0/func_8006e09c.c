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
    u8 pad0[2];
    s8 f2;
    u8 pad3[5];
    s8 f8[0x14];
    s32 f1C;
    s32 f20[4][4];
} Unk6e09c;

s32 func_8006e09c(Unk6e09c *arg0) {
    s8 idx = arg0->f2;
    arg0->f1C = arg0->f20[idx][arg0->f8[idx]];
    arg0->f8[idx]--;
    return 1;
}
