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
    s16 x;
    s16 z;
} Point2s;

typedef struct {
    u8 pad0[0x1AA8];
    s32 unk_1AA8;
    s32 pad1;
    s32 unk_1AB0;
} GlobalDF6B0;

extern s32 func_80032e74();
extern s32 func_80033604(void);
extern s32 func_80040bb4();
extern GlobalDF6B0 D_800df6b0;
extern Point2s ovl31_D_8016c2b0[];
extern u8 ovl31_D_8016c2d0;
extern u8 ovl31_D_8016c2d4[];
extern Point2s ovl31_D_8016c2d8[];
extern u8 ovl31_D_8016c318;

void ovl31_8016bf68(void *arg0) {
    u32 best;
    s32 r;
    s32 x;
    s32 side;
    u8 i;
    u8 base;
    u8 cnt;
    u16 flg;

    best = 0x7FFFFFFF;
    r = func_80033604();
    side = ((r & 0xFF) >> (func_80033604() & 3)) & 1;
    x = *(s32 *)((s8 *)arg0 + 0x28);
    if (x < -0x3A98) {
        side = 0;
    }
    if (x >= -0x2E17) {
        side = 1;
    }
    i = 0;
    base = (side & 0xFF) * 4;
    cnt = 0;
    flg = *(u16 *)((s8 *)arg0 + 0x2B6);
    ovl31_D_8016c2d0 = 0;
    if (flg & 0x20) {
        base = ((side & 0xFF) ^ 1) * 4;
    }
    do {
        if (func_80032e74(arg0, ovl31_D_8016c2b0[base + i].x, ovl31_D_8016c2b0[base + i].z, 0x270) == 0) {
            ovl31_D_8016c2d0 += 1;
            ovl31_D_8016c2d4[cnt] = base + i;
            cnt++;
        }
    } while (++i < 4);
    i = 0;
    base = side * 8;
    ovl31_D_8016c318 = 0;
    do {
        s32 dx = D_800df6b0.unk_1AA8 - ovl31_D_8016c2d8[base + i].x;
        s32 dz = D_800df6b0.unk_1AB0 - ovl31_D_8016c2d8[base + i].z;
        u32 d = func_80040bb4(dx * dx + dz * dz);
        if (d < best) {
            ovl31_D_8016c318 = base + i;
            best = d;
        }
    } while (++i < 8);
}
