typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    u8 pad0[0x215F8];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} Sys9EF50;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5C;
    u32 f60;
} Dma9EF50;

extern void func_8000efa0(void *, s32);
extern void func_8000f020(void);
extern u32 func_80031a20(s32);
extern void func_8006c044(void *, s32);
extern Sys9EF50 D_800c76b0;
extern s32 D_80133250;
extern s32 D_80133290;
extern Dma9EF50 D_80134398;
extern volatile s32 D_801344f4;

void func_8009ef50(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6) {
    u32 x_step;
    u32 y_step;
    u32 slice_step;
    u32 frac_step;
    u32 whole_step;
    u32 frac_acc;
    u32 i;
    u32 h;

    x_step = (u32)((((f32)arg2 * 65536.0) / (f32)arg4) + 1.0);
    y_step = (u32)((((f32)(arg3 - 1) * 65536.0) / (f32)arg5) + 1.0);

    D_80134398.f00 = arg0 & 0x0FFFFFFF;
    D_80134398.f04 = arg1 & 0x0FFFFFFF;
    D_80134398.f08 = arg4;
    D_80134398.f10 = x_step;
    D_80134398.f14 = y_step;
    D_80134398.f18 = arg6 * 2;
    D_80134398.f20 = 0;
    D_80134398.f24 = 0;
    D_80134398.f40 = 0xFFFF7FFF;
    D_80134398.f44 = 0x30004;
    D_80134398.f48 = 0x100F8;
    D_80134398.f4C = 0x40000008;
    D_80134398.f50 = 0x800007;
    D_80134398.f54 = 0x800000FF;
    D_80134398.f1C = (u32)&D_80133290 & 0x0FFFFFFF;
    D_80134398.f58 = x_step * 8;
    D_80134398.f5C = y_step;
    D_80134398.f60 = func_80031a20(((D_800c76b0.f215F8 + 1) << 12) + (D_800c76b0.f215FA * 16) + D_800c76b0.f215FC) | 0x03C00000;
    func_8000f020();

    slice_step = (u32)((((f32)arg5 * 65536.0) / 6.0) + 1.0);
    frac_step = slice_step & 0xFFFF;
    whole_step = slice_step >> 16;
    frac_acc = 0;
    for (i = 0; i < 6; i++) {
        frac_acc += frac_step;
        h = whole_step;
        if (frac_acc & 0xFFFF0000) {
            frac_acc &= 0xFFFF;
            h++;
        }
        D_80134398.f0C = h;
        func_8000efa0(&D_80134398, 0x80);
        D_801344f4 = 2;
        func_8006c044(&D_80133250, 1);
        while (D_801344f4 != 0) {
        }
        D_80134398.f04 += arg6 * (s32)(h << 1);
        D_80134398.f24 += h * y_step;
    }
}
