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

extern f32 func_80077d18();
extern s32 ovl35_80164544();
extern s32 ovl35_80166270();
extern s32 ovl35_801663a4();
extern void (*ovl35_D_80166670[])(void *, s32, s32);
extern u8 ovl35_D_80166780[];
extern u8 ovl35_D_80166794[];

void ovl35_801643d4(void *arg0, s32 arg1, s32 arg2) {
    u8 val;
    u8 *p = (u8 *)arg0 + 0x2B4;

    val = ovl35_D_80166794[*(u8 *)((u8 *)arg0 + 5) - 1];
    if (val != 0 && p[0x11] == 0) {
        ovl35_801663a4(arg0, ovl35_D_80166780[*(u8 *)((u8 *)arg0 + 5) - 1], val);
    } else {
        ovl35_80166270(arg0, 0, ovl35_D_80166780[*(u8 *)((u8 *)arg0 + 5) - 1]);
    }
    if (p[0x23] == 0) {
        func_80077d18(3, arg0);
    }
    p[0x23] = 0;
    ovl35_80164544(arg0);
    *(u8 *)((u8 *)arg0 + 0x2D6) = *(u8 *)((u8 *)arg0 + 5);
    *(s32 *)((u8 *)arg0 + 4) = (p[0xC] << 0x10) + (p[0xD] << 8) + p[0xE] + 0x01000000;
    *(u16 *)((u8 *)arg0 + 0x1E0) = *(u16 *)(p + 0x1C);
    *(u16 *)((u8 *)arg0 + 0x1E2) = *(u16 *)(p + 0x1E);
    *(u16 *)((u8 *)arg0 + 0x1E4) = *(u16 *)(p + 0x20);
    ovl35_D_80166670[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
    p[0xC] = *(u8 *)((u8 *)arg0 + 5);
    p[0xD] = *(u8 *)((u8 *)arg0 + 6);
    p[0xE] = *(u8 *)((u8 *)arg0 + 7);
    *(u16 *)(p + 0x1C) = *(u16 *)((u8 *)arg0 + 0x1E0);
    *(u16 *)(p + 0x1E) = *(u16 *)((u8 *)arg0 + 0x1E2);
    *(u16 *)(p + 0x20) = *(u16 *)((u8 *)arg0 + 0x1E4);
}
