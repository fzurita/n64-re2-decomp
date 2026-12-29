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

extern s32 func_80004ee0();
extern s32 func_80007320();
extern s32 ovl02_D_80184ac0;
extern s32 ovl02_D_80184b20;
extern s32 ovl02_D_80184b24;
extern s32 ovl02_D_80184b28;
void ovl02_8017b44c(s32 arg0) {
    if (*(s32 *)((s32)&ovl02_D_80184b28) == 0) {
        func_80007320(*(s32 *)((s32)&ovl02_D_80184b24), 0x1000);
        func_80004ee0(arg0, *(s32 *)((s32)&ovl02_D_80184b24), *(s32 *)((s32)&ovl02_D_80184b20), 0x1000, 0, ((s32)&ovl02_D_80184ac0));
        *(s32 *)((s32)&ovl02_D_80184b28) = 0x1000;
        *(s32 *)((s32)&ovl02_D_80184b20) += 0x1000;
    }
}
