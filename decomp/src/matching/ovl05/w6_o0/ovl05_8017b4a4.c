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
    u8 pad0[0x538];
    u8 unk538;
} S_800df6b0;

extern s32 func_8004cd88();
extern s32 ovl05_8017b89c();
extern s32 ovl05_8017bf9c();
extern s32 ovl05_8017d468();
extern s32 ovl05_8017d5c4();
extern S_800df6b0 D_800df6b0;
extern void (*ovl05_D_8017e530[])(void);
extern u8 ovl05_D_8017e5c9;
extern u8 ovl05_D_8017e5cc;
extern void *ovl05_D_8017e5d8;
extern u8 ovl05_D_8017e9e4[];
void ovl05_8017b4a4(void) {
    s32 da = 1, db = 2;
    ovl05_8017b89c();
    while (1) {
        ovl05_D_8017e5d8 = &ovl05_D_8017e9e4[D_800df6b0.unk538 * 0xE10];
        ovl05_D_8017e530[ovl05_D_8017e5c9]();
        ovl05_8017d468();
        if (ovl05_D_8017e5cc != 1) {
            ovl05_8017d5c4();
        } else {
            ovl05_8017bf9c();
        }
        func_8004cd88(1);
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
    }
}
