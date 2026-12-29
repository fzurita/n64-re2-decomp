typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x178];
    s32 f1A4;
    u8 pad1A8[4];
    s32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[8];
    s32 f224;
    s32 f228;
    u8 pad22C[0x30];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj;

#define OBJ_F06(o) (*(u8 *)((u8 *)(o) + 6))
#define OBJ_F1EA(o) (*(u8 *)((u8 *)(o) + 0x1EA))

extern void func_80032b5c(Obj *, s32);
extern s32 func_800331b8(void);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_800551e0(void);
extern void func_80077adc(s32, s32 *);
extern s32 func_80089d54(Obj *, s32, s32, s32);

void func_80059530(Obj *arg0) {
    switch (OBJ_F06(arg0)) {
    case 0:
        arg0->f1E8 = 0x02000300;
        OBJ_F06(arg0) = 1;
        arg0->f1E0 = -800;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        func_80077adc(0x04010001, &arg0->f28);
        arg0->f00 &= ~4;
        /* fallthrough */
    case 1:
        if (OBJ_F1EA(arg0) == 0) {
            OBJ_F06(arg0) = 2;
        }
        func_80032b5c(arg0, 0);
        func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        arg0->f1E0 += 150;
        if (arg0->f1AC & 1) {
            OBJ_F06(arg0) = 5;
        }
        break;
    case 2:
        arg0->f1E8 = 0x03000300;
        OBJ_F06(arg0) = 3;
        func_80077adc(0x022A0001, &arg0->f28);
        /* fallthrough */
    case 3:
        func_80032b5c(arg0, 0);
        OBJ_F06(arg0) += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        arg0->f1E0 += 15;
        if (arg0->f1E0 > 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        func_800551e0();
        arg0->f04 = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= 0xED;
        break;
    case 5:
        arg0->f1E8 = 0x300;
        OBJ_F06(arg0) = 6;
        func_80077adc(0x02290001, &arg0->f28);
        func_80077adc(0x04020001, &arg0->f28);
        func_80052bd0(1, 0);
        func_80052c6c(5, 250, 0);
        /* fallthrough */
    case 6:
        OBJ_F06(arg0) += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        break;
    case 7:
        arg0->f1E8 = 0x04000300;
        OBJ_F06(arg0) = 8;
        arg0->f1F4 = 30;
        if (arg0->f1F2 < 150) {
            arg0->f1F4 = 60;
        }
        if (arg0->f1F2 < 70) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 < 30) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 == 0) {
            arg0->f1F4 += 100;
        }
        /* fallthrough */
    case 8:
        {
            s32 dmg;
            func_80089d54(arg0, arg0->f224, arg0->f228, 0x10400);
            dmg = func_800331b8() * 5 + 1;
            arg0->f1F4 -= dmg;
            if (arg0->f1F4 < 0) {
                OBJ_F06(arg0) = 9;
            }
        }
        break;
    case 9:
        arg0->f1E8 = 0x01000300;
        OBJ_F06(arg0) = 10;
        arg0->f26F = 0;
        /* fallthrough */
    case 10:
        if (func_80089d54(arg0, arg0->f224, arg0->f228, 0x400) != 0) {
            OBJ_F06(arg0) = 11;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 11:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            OBJ_F06(arg0) = 4;
        }
        break;
    }
}
