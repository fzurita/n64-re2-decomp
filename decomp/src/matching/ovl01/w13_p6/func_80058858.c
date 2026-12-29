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
    u32 f00;
    u8 pad04[1];
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad0A[0x1E];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f28;
    s32 f2C;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f30;
    u8 pad34[0xF0];
    s32 f124;
    u8 pad128[0xE];
    u16 f136;
    u8 pad138[2];
    u16 f13A;
    u8 pad13C[0x66];
    u8 f1A2;
    u8 pad1A3[5];
    s16 f1A8;
    u8 pad1AA[0xA];
    u16 f1B4;
    u16 f1B6;
    u8 pad1B8[0x28];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x24];
    s32 f22C;
    s32 f230;
    u8 pad234[0x2A];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x10];
    void *f280;
    u8 pad284[0xE4];
} Obj368;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
    u8 pad19A7C[0x74CC];
    Obj368 *f20F48;
} GlobalC76B0;

extern void func_80032b5c(Obj368 *, s32);
extern void func_8004f634(void *, void *, s32, s32);
extern s32 func_8004f774(void *, Obj368 *, u16, s32);
extern void func_80050eb8(Obj368 *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_8005c3e8(Obj368 *);
extern s32 func_80069f1c(void *, u16, s32, s32);
extern void func_80077f30(s32, s32, Obj368 *);
extern s32 func_80089d54(Obj368 *, s32, s32, s32);

extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern Obj368 D_800e18f8[];

void func_80058858(Obj368 *arg0) {
    Obj368 *p;

    switch (arg0->f07) {
    case 0:
        arg0->f07 = 1;
        arg0->f1E8.w = 0x07000700;
        arg0->f00 |= 4;
    case 1:
        arg0->f07 += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200);
        if (arg0->f08 != 0xF) {
            if (arg0->f1E8.b.b1 == 0xE) {
                arg0->f07 = 2;
            }
        } else {
            if (arg0->f1E8.b.b1 == 0x1A) {
                arg0->f07 = 2;
            }
        }
        break;
    case 2:
        arg0->f07 = 3;
        arg0->f1E8.w = 0x08000000;
        arg0->f1E0 = 0x3E8;
        arg0->f1F4 = 0;
        arg0->f26F |= 0x80;
        arg0->f1F4 = 5;
        arg0->f2C += 0x226;
        if (arg0->f08 == 0xF) {
            arg0->f1E0 = 0x258;
            arg0->f1F4 = 3;
            arg0->f2C -= 0x190;
        }
        arg0->f1E4 = 0;
        func_80032b5c(arg0, 0);
        arg0->f207 = 0;
        arg0->f1A2--;
        arg0->f1B4 = arg0->f28.w.l;
        arg0->f1B6 = arg0->f30.w.l;
    case 3:
        arg0->f2C += arg0->f1F4++ * 30;
        arg0->f25E = func_80069f1c(&arg0->f28, arg0->f136, 0x8000, 0);
        arg0->f1A2 = arg0->f2C / -1800;
        for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
            if (p->f00 & 1) {
                if (!(p->f00 & 2)) {
                    func_80050eb8(p);
                    if (func_8004f774(&arg0->f28, p, arg0->f136, 0) != 0) {
                        if (arg0->f25E == p->f124 - p->f13A) {
                            arg0->f280 = p;
                            break;
                        }
                    }
                }
            }
        }
        if (arg0->f280 != NULL) {
            func_8004f634(&D_800e1130, arg0->f280, arg0->f09 << 8, 0x30);
        }
        func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200);
        if (arg0->f1A8 < arg0->f25E) {
            if (arg0->f207 == 0) {
                arg0->f207 = -0x7B;
            }
        }
        if (arg0->f207 & 0x7F) {
            arg0->f207--;
            func_8005c3e8(arg0);
        }
        if (arg0->f25E - 0x12C < arg0->f2C) {
            arg0->f07 = 4;
            func_80052bd0(1, 0);
            func_80052c6c(6, 0x96, 0);
        }
        break;
    case 4:
        arg0->f07 = 5;
        arg0->f1E8.b.b0 = 9;
        if ((arg0->f06 & 0xC) >= 5) {
            arg0->f1E8.b.b0 = 7;
        }
        arg0->f2C = arg0->f25E;
        arg0->f26F &= 0x7F;
        arg0->f1E8.b.b1 = 4;
        arg0->f1E8.b.b2 = 7;
        arg0->f00 &= ~4;
        func_80077f30(1, 4, arg0);
        D_800c76b0.f19A7A |= 4;
    case 5:
        if (arg0->f1E8.b.b1 == 6) {
            func_80077f30(1, 7, arg0);
        }
        arg0->f1A2 = arg0->f2C / -1800;
        if (arg0->f280 != NULL) {
            func_8004f634(&D_800e1130, arg0->f280, arg0->f09 << 8, 0x30);
        }
        arg0->f07 += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200);
        break;
    case 6:
        D_800c76b0.f19A5C &= ~0x40;
        if (arg0->f280 != NULL) {
            func_8004f634(&D_800e1130, arg0->f280, arg0->f09 << 8, 0x3E8);
        }
        arg0->f05 = 0;
        arg0->f06 = 0;
        arg0->f07 = 0;
        break;
    }
}
