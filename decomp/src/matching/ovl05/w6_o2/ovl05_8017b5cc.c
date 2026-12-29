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

extern void func_800274f8();
extern void func_800275c0();
extern void func_8006c070();
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c2;
extern u8 ovl05_D_8017e5c9;
extern u8 ovl05_D_8017e5cc;
extern u8 ovl05_D_8017e5cd;
void ovl05_8017b5cc(void) {
    s32 sp10[2];

    func_8006c070(0);
    if (ovl05_D_8017e5bf & 8) {
        func_800274f8(0x200, 0xC00, 7, 1);
        if (ovl05_D_8017e5cd != 3 && ovl05_D_8017e5cc != 3 && ovl05_D_8017e5cd != 1 && ovl05_D_8017e5cc != 1) {
            sp10[0] = 0x3000;
            sp10[1] = 0x40018F00;
            func_800275c0(0, 0, 0xFFFF, sp10);
        } else {
            func_800275c0(0, 0, 0xFFFF, NULL);
        }
    } else {
        func_800274f8(0x200, 0x1800, 7, 1);
        func_800275c0(0, 0, 0xFFFF, NULL);
    }
    if (ovl05_D_8017e5c2 != 0) {
        ovl05_D_8017e5c9 = 3;
        ovl05_D_8017e5c2 = 0;
    } else {
        ovl05_D_8017e5c2 = 1;
    }
}
