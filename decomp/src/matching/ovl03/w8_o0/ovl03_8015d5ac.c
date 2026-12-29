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
    s32 f0;
    s32 f4;
    u8 pad0[0x19A34];
    s32 unk19A3C;
    u8 pad1[0x7F22];
    u8 unk21962;
} S_800c76b0;

extern s32 func_8004cca8();
extern s32 func_8004cd88();
extern s32 ovl03_8015b26c();
extern S_800c76b0 D_800c76b0;
extern s8 D_800e9174[];
extern s32 ovl03_D_80160870[];
extern s32 ovl03_D_8016087c[];
extern u8 ovl03_D_80160c1c;
extern u8 ovl03_D_80160c1d;
void ovl03_8015d5ac(void) {
    s32 temp_v1;
    s32 temp_v1_2;
    s32 *tbl;

    D_800c76b0.unk19A3C |= 0x400;
    D_800e9174[0xCB] = 0;
    func_8004cca8(1, 2);
    func_8004cd88(1);
    D_800e9174[0xCB] = 1;
    tbl = ovl03_D_80160870;
    temp_v1 = D_800c76b0.unk21962 & 3;
    D_800c76b0.f0 = tbl[temp_v1];
    D_800c76b0.f4 = ovl03_D_8016087c[temp_v1];
    temp_v1_2 = D_800c76b0.unk19A3C;
    if (temp_v1_2 & 0x400) {
        D_800c76b0.unk19A3C = temp_v1_2 & ~0x400;
        if (temp_v1_2 & 8) {
            ovl03_D_80160c1c = 3;
        } else {
            ovl03_8015b26c();
            ovl03_D_80160c1c = 1;
        }
    } else {
        D_800c76b0.unk19A3C = temp_v1_2 & 0xFFFDFFFF;
        ovl03_D_80160c1d = 3;
    }
}
