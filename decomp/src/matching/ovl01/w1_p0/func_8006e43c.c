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
    u8 f2;
    u8 pad3[1];
    s8 f4[0x18];
    s32 f1C;
    u8 pad20[0x120];
    s32 *f140;
    s32 f144[8];
} Unk6e43c;

s32 func_8006e43c(Unk6e43c *arg0) {
    u8 temp_v1;

    temp_v1 = arg0->f2 - 1;
    arg0->f2 = temp_v1;
    arg0->f1C = arg0->f144[(s8) temp_v1];
    arg0->f140 = (s32 *) ((unsigned char *)(((unsigned char *)(arg0) + (((s8) temp_v1 << 5) + 0xC0))) + ((arg0->f4[(s8) temp_v1] * 4) + 4));
    return 1;
}
