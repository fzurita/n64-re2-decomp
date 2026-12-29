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

extern s32 func_80033604();
extern s32 ovl26_801656c0();
extern s32 ovl26_80165770();
extern s32 ovl26_80165980();
extern s32 ovl26_80166b98();

void ovl26_80165d88(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        ovl26_80165980();
        *(s8 *)((u8 *)arg0 + 0x2C1) = 0x46;
        *(s8 *)((u8 *)arg0 + 0x2C3) = 3;
        if (func_80033604() & 1) {
            ovl26_80165770(arg0, 0xE, 0x14);
            ovl26_80166b98(arg0, 0xE, 0);
        } else {
            ovl26_80165770(arg0, 0x14, 0x1A);
            ovl26_80166b98(arg0, 0x14, 0);
        }
    } else {
        ovl26_801656c0(arg0);
    }
}
