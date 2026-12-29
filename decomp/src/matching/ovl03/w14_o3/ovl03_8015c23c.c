typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x258];
        u32 f258;
        u8 pad25C[2];
        u16 f25E;
        u8 pad260[8];
        u32 f268;
        u8 pad26C[0x17F0];
        u32 f1A5C;
    } s18000;
} GameState;

typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    u8 f04;
    s8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    s8 f0D;
} Ovl03State;

extern void func_80077adc(s32, s32);
extern s32 func_8009bea0(s32);
extern void ovl03_8015e384(s32, s32, s32, s32);
extern void ovl03_8015e934(s32);

extern GameState D_800c76b0;
extern s32 D_8010b6f8;
extern Ovl03State ovl03_D_80160c1c;
extern s32 ovl03_D_801614e8;
extern s32 ovl03_D_8016150c;

void ovl03_8015c23c(void) {
    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_8016150c = 0;
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_801614e8 = 0;
        ovl03_D_80160c1c.f03 = 1;
    case 1:
        ovl03_D_80160c1c.f0A -= 0x10;
        ovl03_D_80160c1c.f09++;
        ovl03_D_80160c1c.f0B += 0x10;
        if (ovl03_D_80160c1c.f09 == 8) {
            ovl03_D_80160c1c.f0A = 0;
            ovl03_D_80160c1c.f0B = 0x80;
            ovl03_D_80160c1c.f03++;
        }
        break;
    case 2:
        if (D_800c76b0.s18000.f25E & 0x4000) {
            if (ovl03_D_80160c1c.f06 == 0) {
                ovl03_D_80160c1c.f06++;
                func_80077adc(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25E & 0x1000) {
            if (ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                func_80077adc(0x04040000, 0);
            }
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if ((D_800c76b0.s18000.f25E & 0x8000) && ovl03_D_8016150c != 0) {
                ovl03_D_8016150c--;
                func_80077adc(0x04040000, 0);
            }
            if ((D_800c76b0.s18000.f25E & 0x2000) && ovl03_D_8016150c == 0) {
                ovl03_D_8016150c = 1;
                func_80077adc(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if ((u8)(ovl03_D_80160c1c.f07 - 1) >= 0x30) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.s18000.f268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
        }
        if ((D_800c76b0.s18000.f268 & 0x1000) || (D_800c76b0.s18000.f258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                func_80077adc(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                ovl03_D_80160c1c.f05 = 1;
                if (func_8009bea0(D_8010b6f8) & 1) {
                    ovl03_D_80160c1c.f02 = 7;
                } else {
                    ovl03_D_80160c1c.f02 = 4;
                }
                if (ovl03_D_8016150c & 1) {
                    D_800c76b0.s18000.f1A5C |= 0x80000000;
                } else {
                    D_800c76b0.s18000.f1A5C &= 0x7FFFFFFF;
                }
                func_80077adc(0x04060000, 0);
            }
        }
        break;
    case 3:
        ovl03_D_801614e8 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        ovl03_D_80160c1c.f09--;
        if (ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }
    ovl03_8015e934(ovl03_D_80160c1c.f06);
    ovl03_8015e384(1, 1, 0x1B, ovl03_D_801614e8);
}
