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

extern s32 func_80033604(void);
extern void ovl35_801651c0();
extern void ovl35_801663a4();
extern void (*ovl35_D_80166830[])(void *, s32, s32);
void ovl35_80165618(void *arg0, s32 arg1, s32 arg2) {
    u32 i;
    u8 *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl35_801663a4(arg0, 8, func_80033604() & 3);
        ovl35_801663a4(arg0, 8, (func_80033604() & 3) | 4);
        ovl35_801663a4(arg0, 9, func_80033604() & 3);
        ovl35_801663a4(arg0, 9, (func_80033604() & 3) | 4);
        for (i = 0; i < 13; i++) {
            p = (*(u8 **)((s8 *)(arg0) + (0x234))) + i * 0x178;
            (*(s32 *)(p + 0x60)) = 0x301040;
            (*(s16 *)(p + 0x124)) = 0x1000;
            (*(s16 *)(p + 0x126)) = 0x1000;
            (*(s16 *)(p + 0x128)) = 0x1000;
            (*(s32 *)(p)) |= 0x400;
        }
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x178;
        (*(s32 *)(p)) |= 0x10;
        (*(s16 *)(p + 0x130)) = 0;
        (*(s16 *)(p + 0x132)) = 0;
        (*(s16 *)(p + 0x136)) = 0x1E;
        (*(s8 *)(p + 0x134)) = 0x1E;
        (*(s8 *)(p + 0x135)) = 0x1E;
        ovl35_801651c0(arg0, arg1, arg2, p);
    } else {
        ovl35_D_80166830[(*(u8 *)((s8 *)(arg0) + (6)))](arg0, arg1, arg2);
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) != 0) {
        for (i = 3; i < 7; i++) {
            p = (*(u8 **)((s8 *)(arg0) + (0x234))) + i * 0x178;
            if ((*(s16 *)(p + 0x124)) >= 0xC01) {
                (*(s16 *)(p + 0x124)) -= 0x40;
                (*(u16 *)(p + 0x126)) -= 0x40;
                (*(u16 *)(p + 0x128)) -= 0x40;
            }
        }
    }
}
