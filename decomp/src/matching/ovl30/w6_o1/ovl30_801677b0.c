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

typedef struct {
    u8 pad[0x1F4];
    s16 f1F4;
} StructE1130;

extern s32 func_80033144(void *, StructE1130 *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void ovl30_80167598(s32);
extern void ovl30_801675bc(void *, s32, s32);
extern void ovl30_801675ec(void);
extern s32 ovl30_8016760c(void);
extern StructE1130 D_800e1130;

s32 ovl30_801677b0(void *arg0, s32 arg1) {
    if (ovl30_8016760c() != 0) {
        if (func_80059e00((arg1 & 2) ? 0xA : 0x14, 0) != 2) {
            StructE1130 *p = &D_800e1130;
            if (arg1 != 0) {
                ovl30_801675bc(arg0, 2, func_80033144(arg0, p) & 0xFF);
            } else {
                ovl30_80167598((func_80033144(arg0, p) + 2) & 0xFF);
            }
            func_80052bd0(8, 0);
            func_80052c6c(8, 0xFA, 4);
            p->f1F4 = arg1 & 1;
            return 1;
        }
        ovl30_801675ec();
        return -1;
    }
    return 0;
}
