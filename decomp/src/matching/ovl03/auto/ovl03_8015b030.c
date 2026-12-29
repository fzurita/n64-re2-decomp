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

extern s32 func_8004cd88();
extern s32 func_80052bbc();
extern s32 ovl03_8015fc08();
extern s32 D_800e90f8;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern s32 D_8010bfa8;
extern s32 ovl03_D_80160b38;
extern u8 ovl03_D_80160c1c;
void ovl03_8015b030(void) {
    D_800e911c = -1;
    D_800e9120 = -1;
    D_8010bfa8 = 1;
    D_800e90f8 = 1;
    func_80052bbc(0x5000, 0xA02);
    ovl03_D_80160c1c = 0;
    do {
        if ((u8) ovl03_D_80160c1c >= 2U) {
            ovl03_8015fc08();
        }
        ((s32 (*)()) (&ovl03_D_80160b38)[ovl03_D_80160c1c])();
        func_8004cd88(1);
    } while (1);
}
