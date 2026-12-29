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
    u8 pad0[0x18539];
    u8 unk18539;
    u8 pad1[0x1502];
    s32 unk19A3C;
    u8 pad2[0x1C];
    s32 unk19A5C;
    u8 pad3[0x212];
    u16 unk19C72;
    u8 pad4[0xC0];
    u16 unk19D34;
    u8 unk19D36;
    u8 pad5[0x7752];
    u8 unk21489;
    u8 pad6[2];
    u8 unk2148C;
    u8 unk2148D;
    u8 unk2148E;
    u8 unk2148F;
    u16 unk21490;
    u8 pad7[2];
    s32 unk21494;
    u8 unk21498;
    u8 unk21499;
    u16 unk2149A;
} S_800c76b0;

typedef struct {
    u8 pad[8];
    u8 unk8;
    u8 unk9;
    u8 unkA;
} S_8012bf98;

extern s32 func_800750b0();
extern void func_8007604c();
extern S_800c76b0 D_800c76b0;
extern u8 D_800e923e;
extern u8 D_80119e73;
extern u8 D_80119e74;
extern S_8012bf98 D_8012bf98;

void ovl04_8017f770(void) {
    D_800c76b0.unk19A5C = D_800c76b0.unk21494;
    if (D_800c76b0.unk21494 & 0x04000000) {
        D_800c76b0.unk19A3C |= 0x20;
    }
    func_8007604c(D_800c76b0.unk21489);
    D_8012bf98.unkA = D_800c76b0.unk21498;
    D_8012bf98.unk8 = D_800c76b0.unk21499;
    D_800c76b0.unk19C72 = D_800c76b0.unk2149A;
    D_800c76b0.unk19D36 = D_800c76b0.unk2148F;
    D_800c76b0.unk19D34 = D_800c76b0.unk21490;
    D_80119e73 = D_800c76b0.unk2148C;
    D_80119e74 = D_800c76b0.unk2148D;
    func_800750b0(1);
    D_800c76b0.unk18539 = D_800c76b0.unk21489;
    D_800e923e = D_800c76b0.unk2148E;
}
