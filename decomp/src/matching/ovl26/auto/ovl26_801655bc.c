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

extern s32 ovl26_8016561c();
extern s32 ovl26_801656c0();
extern s32 ovl26_80166b98();
void ovl26_801655bc(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl26_8016561c();
        if ((*(u8 *)((s8 *)(arg0) + (5))) != 1) {
            ovl26_80166b98(arg0, 0xA, 1);
        }
    } else {
        ovl26_801656c0(arg0);
    }
}
