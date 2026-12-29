typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 f_0x0;
    u8 pad_04;
    s8 f_0x5;
    u8 f_0x6;
    u8 f_0x7;
    u8 f_0x8;
    u8 f_0x9;
    u8 pad_0A[0x22];
    s32 f_0x2C;
    u8 pad_30[0x36];
    u16 f_0x66;
    u8 pad_68[0x13A];
    u8 f_0x1A2;
    u8 pad_1A3[5];
    s16 f_0x1A8;
    u8 pad_1AA[0x36];
    s16 f_0x1E0;
    u8 pad_1E2[6];
    union {
        struct {
            s8 f_1E8;
            u8 f_1E9;
            s8 f_1EA;
            u8 f_1EB;
        } b;
        u32 w;
    } anim;
    u8 pad_1EC[0x28];
    s32 *f_0x214;
    u8 pad_218[4];
    s32 f_0x21C;
    s32 f_0x220;
    u8 pad_224[8];
    s32 f_0x22C;
    s32 f_0x230;
    u8 pad_234[0x2A];
    s16 f_0x25E;
    u8 pad_260[0xF];
    u8 f_0x26F;
    u8 pad_270[0x10];
    s32 f_0x280;
} Obj584DC;

typedef struct {
    u8 pad_0[0x19A5C];
    s32 f_0x19A5C;
    u8 pad_19A60[0x1A];
    u16 f_0x19A7A;
} SysC76B0;

extern void func_80032b5c(Obj584DC *, s32);
extern u32 func_80033604(void);
extern void func_8004f634(void *, s32, s32, s32);
extern void func_8005c3e8(Obj584DC *);
extern void func_80077f30(s32, s32, Obj584DC *);
extern s32 func_80089d54(Obj584DC *, s32, s32, s32);
extern SysC76B0 D_800c76b0;
extern s32 D_800e1130;

void func_800584dc(Obj584DC *arg0) {
    switch (arg0->f_0x7) {
    case 0:
        arg0->f_0x7 = 1;
        arg0->anim.b.f_1E8 = 6;
        if (arg0->f_0x6 & 2) {
            arg0->anim.b.f_1E8 = 7;
        }
        arg0->anim.b.f_1EA = 7;
        arg0->anim.b.f_1E9 = 0;
        arg0->anim.w = 0x700;
        arg0->f_0x1E0 = 0x32;
        D_800c76b0.f_0x19A5C |= 0x40;
        arg0->f_0x0 |= 4;
    case 1:
        func_80089d54(arg0, arg0->f_0x21C, arg0->f_0x220, 0x200);
        if (arg0->f_0x66 & 0x200) {
            arg0->f_0x66 += (arg0->f_0x66 >> 2) & 0xFF;
        } else {
            arg0->f_0x66 -= (arg0->f_0x66 >> 2) & 0xFF;
        }
        if (!(arg0->f_0x66 & 0x3E0)) {
            arg0->f_0x66 &= 0xFF00;
            arg0->f_0x7 = 2;
            if (arg0->f_0x6 & 2) {
                arg0->f_0x5 = 9;
                arg0->f_0x7 = 0;
            }
        }
        return;
    case 2:
        arg0->f_0x7 = 3;
        arg0->anim.b.f_1E8 = 6;
        arg0->anim.b.f_1EA = 3;
    case 3:
        if (arg0->f_0x280 != 0) {
            func_8004f634(&D_800e1130, arg0->f_0x280, arg0->f_0x9 << 8, 4);
        }
        if (arg0->anim.b.f_1E9 == 0x11) {
            arg0->f_0x26F |= 0x80;
            arg0->f_0x1A2++;
            arg0->f_0x0 |= 8;
        }
        if (arg0->f_0x8 != 0xF) {
            if (arg0->anim.b.f_1E9 == 0x1D) {
                arg0->f_0x1E0 = 0x3E8;
                func_80032b5c(arg0, 0);
                arg0->f_0x2C -= 0x708;
                arg0->f_0x25E -= 0x708;
            }
            if (arg0->anim.b.f_1E9 == 0x31) {
                arg0->f_0x26F &= 0x7F;
                arg0->f_0x0 &= ~4;
                arg0->f_0x0 &= ~8;
            }
        } else {
            if (arg0->anim.b.f_1E9 == 0x39) {
                if (func_80033604() & 3) {
                    arg0->anim.w = 0x06560500;
                }
            }
            if (arg0->anim.b.f_1E9 == 0x63) {
                arg0->f_0x1E0 = 0x224;
                func_80032b5c(arg0, 0);
                arg0->f_0x2C -= 0x708;
                arg0->f_0x25E -= 0x708;
            }
            if (arg0->anim.b.f_1E9 == 0x77) {
                arg0->f_0x26F &= 0x7F;
                arg0->f_0x0 &= ~4;
                arg0->f_0x0 &= ~8;
            }
        }
        arg0->f_0x7 += func_80089d54(arg0, arg0->f_0x22C, arg0->f_0x230, 0x400);
        if (arg0->f_0x1A8 < arg0->f_0x25E) {
            if (arg0->anim.b.f_1E9 < 0xF && (arg0->anim.b.f_1E9 & 1)) {
                func_8005c3e8(arg0);
            }
        }
        break;
    case 4:
        if (arg0->f_0x280 != 0) {
            func_8004f634(&D_800e1130, arg0->f_0x280, arg0->f_0x9 << 8, 0x3E8);
        }
        arg0->f_0x5 = 0;
        arg0->f_0x6 = 0;
        arg0->f_0x7 = 0;
        D_800c76b0.f_0x19A5C &= ~0x40;
        return;
    }
    if (*arg0->f_0x214 & 0x4000) {
        func_80077f30(1, (((u32)(*arg0->f_0x214 & 0x2000) >> 13) * 3) + 4, arg0);
        D_800c76b0.f_0x19A7A |= 4;
    }
}
