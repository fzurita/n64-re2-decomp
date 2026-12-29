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

extern s32 func_800837ac();
extern s32 ovl36_801621f8();
extern s32 ovl36_80162408();
extern s32 D_800e8d00;
void ovl36_8016217c(void *arg0, s32 arg1, s32 arg2) {
    if (func_800837ac(&D_800e8d00, 0x1F) == 0) {
        if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
            ovl36_801621f8(arg0, arg1, arg2);
            return;
        }
        ovl36_80162408(arg0, arg1, arg2);
    }
}
