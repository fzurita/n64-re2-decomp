typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x3C];
    s32 f70;
    u8 pad74[0x16C];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
    u8 pad2CC[2];
    s8 f2CE;
} Work14;

typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
} Work14Alt;

extern void func_80036e70(void *);
extern u32 func_8006a7ec(s32);
extern void func_80077d18(s32, void *);
extern s32 func_8008a994(void *, s32, s32, s32);
extern void ovl14_801629c0(void *);
extern void ovl14_80162ba4(void *, void *, s32);
extern void ovl14_80166c7c(void *);
extern s32 ovl14_D_80168bf4[][2];

void ovl14_8016775c(Work14 *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 y;

    switch (arg0->f07) {
    case 0:
        arg0->f26F |= 0x80;
        func_80077d18(7, arg0);
        ovl14_80162ba4(arg0, ovl14_D_80168bf4[arg0->f2CB], 0);
        arg0->f1E8 = 0x22000000;
        arg0->f07 = 1;
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1F4 = 4;
        arg0->f2C8 |= 2;
    case 1:
        arg0->f07 += func_8008a994(arg0, arg1, arg2, 0x1000);
        if (((Work14Alt *)arg0)->f1E9 < 6) {
            arg0->f1E2 = 0;
        }
        break;
    case 2:
        arg0->f2C += 0x4F5;
        switch (func_8006a7ec(arg0->f70)) {
        case 0:
        case 1:
            break;
        case 2:
            arg0->f28 -= 0x258;
            break;
        case 3:
            arg0->f28 += 0x258;
            break;
        case 4:
            arg0->f30 -= 0x258;
            break;
        case 5:
            arg0->f30 += 0x258;
            break;
        }
        func_80036e70(arg0);
        arg0->f07++;
    case 3:
        arg0->f1E8 = 0x19000000;
        func_8008a994(arg0, arg1, arg2, 0x400);
        if (arg0->f2C >= 0) {
            arg0->f2BC = 0;
            ovl14_801629c0(arg0);
            arg0->f1E8 = 0x19000000;
            arg0->f00 &= ~8;
            arg0->f07++;
            goto do_anim;
        }
        break;
    case 5:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= 0x7F;
            arg0->f00 &= ~0xC;
            arg0->f06++;
            break;
        } else {
            arg0->f1E8 = 0x16000000;
            arg0->f07++;
        }
    case 4:
    case 6:
    do_anim:
        arg0->f07 += func_8008a994(arg0, arg1, arg2, 0x1000);
        break;
    case 7:
        arg0->f2CE = 3;
        arg0->f26F &= 0x7F;
        arg0->f00 &= ~0xC;
        ovl14_80166c7c(arg0);
        break;
    }
    y = arg0->f2C + arg0->f1E2;
    if (y + 0x48 < 0) {
        arg0->f2C = y;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
        arg0->f1E2 += 0x30;
    } else {
        arg0->f2C = arg0->f25E;
    }
}
