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

extern void func_800274e4();
extern void func_800274f8();
extern void func_800275c0();
extern s32 func_8002767c();
extern u8 ovl05_D_8017de20[];
extern u8 ovl05_D_8017df58[];
extern u8 ovl05_D_8017e5bc;
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c4[];
extern u8 ovl05_D_8017e5c9;
extern u8 ovl05_D_8017e5cc;
extern u8 ovl05_D_8017e5cd;

void ovl05_8017b6b0(void) {
    s32 sp10[2];

    if (func_8002767c(0) != 0) {
        ovl05_D_8017df58[(ovl05_D_8017de20[ovl05_D_8017e5cc * 2] + ovl05_D_8017e5c4[ovl05_D_8017e5cc]) * 8] = 5;
        if (ovl05_D_8017e5bf & 8) {
            func_800274f8(0x200, -0xC00, 7, 1);
            if (ovl05_D_8017e5cd == 3 || ovl05_D_8017e5cc == 3 || ovl05_D_8017e5cd == 1 || ovl05_D_8017e5cc == 1) {
                if (ovl05_D_8017e5cd == 3 || ovl05_D_8017e5cd == 1) {
                    func_800274e4(4, 1);
                    ovl05_D_8017e5bf |= 1;
                    func_800274e4(3, 0);
                    if (ovl05_D_8017e5cd == 3) {
                        ovl05_D_8017e5bc = 1;
                    } else {
                        ovl05_D_8017e5bc = 0;
                    }
                    ovl05_D_8017e5c9 = 5;
                } else {
                    func_800274e4(4, 1);
                    ovl05_D_8017e5c9 = 0;
                    ovl05_D_8017e5bf &= ~1;
                }
                func_800275c0(0, 0x7FFF, 0xFFFF, 0);
            } else {
                sp10[0] = 0x3000;
                sp10[1] = 0x40018F00;
                func_800275c0(0, 0x7FFF, 0xFFFF, sp10);
                ovl05_D_8017e5c9 = 0;
            }
            ovl05_D_8017e5cc = ovl05_D_8017e5cd;
        } else {
            func_800274f8(0x200, 0, 7, 1);
            func_800275c0(0, 0x7FFF, 1, 0);
            ovl05_D_8017e5c9 = 4;
        }
    }
}
