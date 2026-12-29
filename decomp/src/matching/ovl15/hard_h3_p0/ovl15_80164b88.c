typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad00[4];
    union {
        u32 w;
        u8 b[4];
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x178];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x2C];
    s32 f218;
    u8 pad21C[0x10];
    s32 f22C;
    s32 f230;
    u8 pad234[0x28];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(Work *, s32, s32, s32);

void ovl15_80164b88(Work *arg0) {
    s32 r;

    switch (arg0->f04.b[2]) {
    case 0:
        func_80077adc(0x04020001, &arg0->f28);
        arg0->f1E8 = 0x14000300;
        arg0->f04.b[2] = 1;
        arg0->f1E0 = 800;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
    case 1:
        func_80032b5c(arg0, 0);
        arg0->f04.b[2] += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400);
        do { arg0->f1E0 -= 120; } while (0);
        if (((u32)arg0 << 1) & 1U) { arg0->f1E2 = 0; }
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
    case 4:
        arg0->f1E8 = 0x11000300;
        arg0->f04.b[2] = 5;
        arg0->f26F = 0;
    case 5:
        r = func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400);
        r += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400);
        if (r != 0) {
            arg0->f04.b[2] = 6;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 6:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            arg0->f04.w = 0x01000000;
            arg0->f26F = 0;
            arg0->f25C &= ~0x12;
        }
        break;
    }
}
