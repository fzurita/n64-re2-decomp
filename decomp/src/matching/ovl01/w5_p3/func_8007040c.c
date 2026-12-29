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
    u8 pad0[0x1C];
    u8 *f1c;
    u8 pad1[0x154 - 0x20];
    s32 f154;
} S7040c;

extern void func_8006e838(u32, s32, s32);
extern s32 func_800704e0(s32, u32);

s32 func_8007040c(S7040c *arg0) {
    u8 *p = arg0->f1c;
    u32 v1 = *(u16 *)(p + 2);
    s32 v2 = *(s16 *)(p + 4);

    func_8006e838(v1 >> 8, func_800704e0(arg0->f154, v1 & 0xFF), v2);
    arg0->f1c += 6;
    return 1;
}
