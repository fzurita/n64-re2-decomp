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

extern void func_800334c8();
extern s32 func_80040bb4();
extern s32 func_80089d54();
extern GlobalC76B0 D_800c76b0;

void ovl30_80164784(void *arg0, s32 arg1, s32 arg2) {
    s32 dx;
    s32 dz;
    s32 v;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x01000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        dx = 0x1388 - D_800c76b0.f_19AA8;
        dz = -0x40D8 - D_800c76b0.f_19AB0;
        *(u16 *)((u8 *)arg0 + 0x1F4) = func_80040bb4(dx * dx + dz * dz) >> 4;
        *(u16 *)((u8 *)arg0 + 0x1AA) |= 0x4400;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    v = *(s16 *)((u8 *)arg0 + 0x1E0);
    if (v < 0) {
        v = -v;
    }
    *(s16 *)((u8 *)arg0 + 0x1F4) -= v;
    if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0) {
        *(s16 *)((u8 *)arg0 + 6) = 0x200;
    }
}
