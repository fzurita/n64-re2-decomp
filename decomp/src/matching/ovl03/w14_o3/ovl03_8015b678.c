typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25E];
        u16 f25E;
        u8 pad260[0x17DC];
        u32 f1A3C;
        u8 pad1A40[0xB];
        u8 f1A4B;
        u8 pad1A4C[0x10];
        u32 f1A5C;
    } s18000;
} GameState;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    u8 f04;
    u8 f05;
    u8 pad06[8];
    u16 f0E;
    s16 f10;
    s16 f12;
} Ovl03State;

extern void func_80004cfc(u16, void *, u32, void *);
extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_8004cd88(s32);
extern void func_80077adc(s32, s32);
extern void ovl03_8015ba60(void);
extern void ovl03_8015bc3c(void);
extern void ovl03_8015be7c(void);
extern void ovl03_8015c23c(void);
extern void ovl03_8015c60c(void);
extern void ovl03_8015cae0(void);
extern void ovl03_8015ce7c(void);
extern void ovl03_8015d268(void);
extern void ovl03_8015fbb8(void);
extern void ovl03_8015fc08(void);

extern GameState D_800c76b0;
extern s32 D_801317c8;
extern s32 ovl03_D_80160410;
extern u16 ovl03_D_80160b64[];
extern Ovl03State ovl03_D_80160c1c;

void ovl03_8015b678(void) {
    ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
    func_800274f8(0x200, 0, 7, 1);
    func_800275c0(0, ovl03_D_80160c1c.f10, 0, 0);
    if (func_8002767c(0) != 0) {
        ovl03_D_80160c1c.f12 = 0;
        ovl03_D_80160c1c.f10 = -1;
    }
    ovl03_D_80160c1c.f0E++;
    if (ovl03_D_80160c1c.f0E >= 1800) {
        if (ovl03_D_80160c1c.f0E == 1800) {
            ovl03_D_80160c1c.f12 = 0x100;
            ovl03_D_80160c1c.f10 = 0;
        } else if (func_8002767c(0) != 0) {
            func_800274f8(0x200, 0, 7, 1);
            func_800275c0(0, 0x7FFF, 0, 0);
            D_800c76b0.s18000.f1A3C |= 0x2000;
            if (D_800c76b0.s18000.f1A4B & 1) {
                D_800c76b0.s18000.f1A5C |= 0x80000000;
            } else {
                D_800c76b0.s18000.f1A5C &= 0x7FFFFFFF;
            }
            func_80004cfc(ovl03_D_80160b64[D_800c76b0.s18000.f1A4B], &D_801317c8, 0x80000000, &ovl03_D_80160410);
            D_800c76b0.s18000.f1A4B++;
            if (D_800c76b0.s18000.f1A4B >= 6) {
                D_800c76b0.s18000.f1A4B = 0;
            }
            ovl03_D_80160c1c.f01 = 3;
        }
        if (D_800c76b0.s18000.f25E & 0x9FF) {
            func_80077adc(0x04050000, 0);
            ovl03_D_80160c1c.f0E = 0;
            ovl03_D_80160c1c.f12 = -0x1000;
            ovl03_D_80160c1c.f03 = 0;
        }
    } else {
        if (D_800c76b0.s18000.f25E != 0) {
            ovl03_D_80160c1c.f0E = 0;
        }
        switch (ovl03_D_80160c1c.f02) {
        case 0:
            ovl03_8015bc3c();
            break;
        case 1:
            ovl03_8015be7c();
            break;
        case 2:
            ovl03_8015d268();
            break;
        case 3:
            ovl03_8015c23c();
            break;
        case 4:
            ovl03_8015cae0();
            break;
        case 5:
            ovl03_8015ce7c();
            break;
        case 6:
            ovl03_D_80160c1c.f01 = ovl03_D_80160c1c.f05 + 2;
            if (ovl03_D_80160c1c.f01 != 4) {
                func_80077adc(0x04000000, 0);
                func_800274f8(0x100, -0x800, 7, 1);
                while (func_8002767c(0) == 0) {
                    ovl03_8015ba60();
                    ovl03_8015fc08();
                    func_8004cd88(1);
                }
                func_800274f8(0x200, 0x800, 7, 1);
                func_800275c0(0, 0x200, 0x1085, 0);
                while (func_8002767c(0) == 0) {
                    ovl03_8015ba60();
                    ovl03_8015fc08();
                    func_8004cd88(1);
                }
            } else {
                func_80077adc(0x04060000, 0);
                func_800274f8(0x200, 0x1800, 7, 1);
                func_800275c0(0, 0x200, 0x1085, 0);
                while (func_8002767c(0) == 0) {
                    ovl03_8015fc08();
                    ovl03_8015ba60();
                    func_8004cd88(1);
                }
            }
            func_800274f8(0x200, 0, 7, 1);
            func_800275c0(0, 0x7FFF, 0xFFFF, 0);
            func_8004cd88(1);
        case 7:
            ovl03_8015c60c();
            break;
        }
    }
    ovl03_8015fbb8();
}
