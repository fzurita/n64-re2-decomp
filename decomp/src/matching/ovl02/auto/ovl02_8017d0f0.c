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

extern s32 ovl02_8017d158();
extern s32 ovl02_D_80185810;
extern s32 ovl02_D_80185824;
extern s32 ovl02_D_8018625c;
extern s32 ovl02_D_80186c94;
s32 ovl02_8017d0f0(void) {
    s32 temp_s1;

    *(s32 *)((s32)&ovl02_D_80186c94) = ((s32)&ovl02_D_80185824);
    temp_s1 = ovl02_8017d158();
    if (*(s32 *)((s32)&ovl02_D_80185810) != 0) {
        *(s32 *)((s32)&ovl02_D_80186c94) = ((s32)&ovl02_D_8018625c);
        ovl02_8017d158();
        *(s32 *)((s32)&ovl02_D_80186c94) = ((s32)&ovl02_D_80185824);
    }
    return temp_s1;
}
