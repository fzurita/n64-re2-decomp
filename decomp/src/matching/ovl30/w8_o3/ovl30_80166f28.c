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
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
} GlobalC76B0;

extern s32 func_80032e74();
extern s32 func_80033604();
extern s32 ovl30_801671cc();
extern void ovl30_8016721c();
extern GlobalC76B0 D_800c76b0;
extern s8 ovl30_D_80167d6a;

void ovl30_80166f28(s32 arg0, void *arg1) {
    switch (*(u8 *)((u8 *)arg1 + 0x11)) {
    case 0:
        *(u8 *)((u8 *)arg1 + 0x11) = 1;
        ovl30_D_80167d6a = -7;
    case 1:
        if (ovl30_801671cc(func_80033604() & 3) > 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 2;
        }
        break;
    case 2:
        if (ovl30_801671cc((s16)(-(func_80033604() & 3))) < 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 3;
            *(u8 *)((u8 *)arg1 + 0x12) = (func_80033604() & 3) * 0x1E + 1;
        }
        break;
    case 3:
        if (--(*(u8 *)((u8 *)arg1 + 0x12)) == 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 1;
        }
        break;
    }
    if (func_80032e74(arg0, D_800c76b0.f_19AA8, D_800c76b0.f_19AB0, 1) > 0) {
        ovl30_8016721c(2);
    } else {
        ovl30_8016721c(-2);
    }
}
