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

extern s32 func_80004cfc();
extern void func_8002607c();
extern s32 func_800479c8();
extern s32 D_8010b6e8;
extern s32 ovl05_D_8017de0c;
extern s32 ovl05_D_8017e594;
extern s32 ovl05_D_8017e5b0;
extern u8 ovl05_D_8017e5bc;
extern u8 ovl05_D_8017e5be;
extern u8 ovl05_D_8017e5c9;
void ovl05_8017db90(void) {
    u16 sp10[2] = { 0x14CA, 0x14C9 };
    s32 ret;

    ret = func_80004cfc(sp10[ovl05_D_8017e5bc], D_8010b6e8, 0x80000000, &ovl05_D_8017de0c);
    func_8002607c(D_8010b6e8);
    if (ovl05_D_8017e5bc == 0) {
        ret = func_800479c8(ovl05_D_8017e5b0, &ovl05_D_8017e594, 0x14CB, 1);
    }
    if (ret == -1) {
        ovl05_D_8017e5be |= 1;
    }
    ovl05_D_8017e5c9 = 0;
}
