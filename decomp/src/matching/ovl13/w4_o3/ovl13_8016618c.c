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

extern s32 func_80037780();
extern s32 D_800e9028;
void ovl13_8016618c(void *arg0) {
    u16 sp[3];

    sp[0] = (*(u16 *)((s8 *)(arg0) + (0x2A)));
    sp[1] = (*(u16 *)((s8 *)(arg0) + (0x2E)));
    sp[2] = (*(u16 *)((s8 *)(arg0) + (0x32)));
    func_80037780(0x50C00, (*(s16 *)((s8 *)(arg0) + (0x66))), &D_800e9028, sp);
}
