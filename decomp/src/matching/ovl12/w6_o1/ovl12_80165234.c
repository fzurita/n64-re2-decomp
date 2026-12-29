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
    u8 pad[0x19A3C];
    s32 f19A3C;
} GlobalC76B0;

typedef struct {
    s32 f0;
    u8 pad4[3];
    u8 f7;
    u8 pad8[0x1E5];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
} Obj_ovl12_80165234;

extern s32 func_80033604(void);
extern GlobalC76B0 D_800c76b0;
extern u16 ovl12_D_80166c98[];
extern u16 ovl12_D_80166cb8[];

void ovl12_80165234(Obj_ovl12_80165234 *arg0) {
    s32 r;

    if (arg0->f7 == 0) {
        arg0->f7 = 1;
        r = func_80033604() & 3;
        { s32 val;
        if (D_800c76b0.f19A3C & 0x20) val = ovl12_D_80166cb8[func_80033604() & 0xF] + r;
        else val = ovl12_D_80166c98[func_80033604() & 0xF] + r;
        arg0->f1F2 = val; }
        arg0->f1EF = 0xD;
        arg0->f1EE = 0xD;
        arg0->f1ED = 0xD;
        arg0->f0 &= 0xE3FFFFFF;
        arg0->f26F |= 0x80;
    }
}
