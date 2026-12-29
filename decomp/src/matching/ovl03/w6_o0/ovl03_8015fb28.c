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
    u8 pad0[0x1C];
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 pad1F[9];
} Entry03;

typedef struct {
    u8 pad0[0x204];
    s32 unk204;
} S_800df6b0;

extern s32 func_80043988();
extern S_800df6b0 D_800df6b0;
extern Entry03 ovl03_D_80160c1c[];
void ovl03_8015fb28(s32 arg0) {
    u32 i;

    for (i = 0; i < 1U; i++) {
        ovl03_D_80160c1c[i].f1E = (u8)arg0;
        ovl03_D_80160c1c[i].f1D = (u8)arg0;
        ovl03_D_80160c1c[i].f1C = (u8)arg0;
        D_800df6b0.unk204 = func_80043988(D_800df6b0.unk204, &ovl03_D_80160c1c[i].f1C, 0, 0);
    }
}
