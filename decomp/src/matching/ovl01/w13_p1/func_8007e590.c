typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
    u8 pad19A7C[0x2C0];
    void *f19D3C;
} GlobalC76B0;

typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04;
    u8 f05;             /* 0x005 */
    u8 f06;             /* 0x006 */
    u8 f07;             /* 0x007 */
    u8 f08;             /* 0x008 */
    u8 pad09[0x1F];
    s32 x;              /* 0x028 */
    s32 y;              /* 0x02C */
    s32 z;              /* 0x030 */
    u16 f34;            /* 0x034 */
    u16 f36;            /* 0x036 */
    u16 f38;            /* 0x038 */
    u8 pad3A[0x2C];
    u16 f66;            /* 0x066 */
    u8 pad68[0x13A];
    u8 f1A2;            /* 0x1A2 */
    u8 pad1A3[0x11];
    u16 f1B4;           /* 0x1B4 */
    u16 f1B6;           /* 0x1B6 */
    u8 pad1B8[0x28];
    u16 f1E0;           /* 0x1E0 */
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;             /* 0x1E8 */
    u8 pad1EC[0x28];
    u32 *f214;          /* 0x214 */
    u8 pad218[4];
    s32 f21C;           /* 0x21C */
    s32 f220;           /* 0x220 */
    u8 pad224[8];
    s32 f22C;           /* 0x22C */
    s32 f230;           /* 0x230 */
    u8 pad234[0x2A];
    s16 f25E;           /* 0x25E */
    u8 pad260[0xF];
    u8 f26F;            /* 0x26F */
    u8 pad270[0x40];
    u16 f2B0;           /* 0x2B0 */
} Obj7e590;

extern void func_80032b5c(Obj7e590 *, s32);
extern void func_80077f30(s32, s32, Obj7e590 *);
extern s32 func_80089d54(Obj7e590 *, s32, s32, s32);

extern GlobalC76B0 D_800c76b0;
extern u16 D_8010ba78[];

void func_8007e590(Obj7e590 *arg0) {
    u32 tmp;

    switch (arg0->f07) {
        case 0:
            arg0->f07 = 1;
            arg0->f1E8.b.b0 = 6;
            if (arg0->f06 & 2) {
                arg0->f1E8.b.b0 = 7;
            }
            arg0->f1E8.b.b2 = 7;
            arg0->f1E8.b.b1 = 0;
            arg0->f1E8.w = 0x700;
            arg0->f1E0 = 50;
            arg0->f66 = arg0->f2B0;
            arg0->flags |= 4;
        case 1:
            func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
            if (arg0->f66 & 0x200) {
                arg0->f66 += (arg0->f66 >> 2) & 0xFF;
            } else {
                arg0->f66 -= (arg0->f66 >> 2) & 0xFF;
            }
            if (!(arg0->f66 & 0x3E0)) {
                arg0->f66 &= 0xFF00;
                arg0->f07 = 2;
                if (arg0->f06 & 2) {
                    arg0->f07 = 0;
                    arg0->f05++;
                }
            }
            return;
        case 2:
            arg0->f07 = 3;
            arg0->f1E8.b.b0 = 6;
            arg0->f1E8.b.b2 = 3;
        case 3:
            if (arg0->f1E8.b.b1 == 0x11) {
                arg0->f26F |= 0x80;
            }
            if (arg0->f08 == 0x45 || arg0->f08 == 0x4F) {
                if (arg0->f1E8.b.b1 == 0x63) {
                    arg0->f1E8.b.b2 = 0;
                    if (arg0->f08 < 0x10) {
                        arg0->f1E0 = D_8010ba78[arg0->f08 + 0x10];
                    } else {
                        arg0->f1E0 = D_8010ba78[arg0->f08 - 0x40];
                    }
                    func_80032b5c(arg0, 0);
                    arg0->y -= 0x708;
                    arg0->f25E -= 0x708;
                    arg0->f1A2++;
                    arg0->f34 = arg0->f1B4 = arg0->x;
                    arg0->f38 = arg0->f1B6 = arg0->z;
                    arg0->f36 = arg0->y;
                }
                if (arg0->f1E8.b.b1 == 0x77) {
                    arg0->f26F &= 0x7F;
                    arg0->flags &= ~4;
                }
            } else {
                if (arg0->f1E8.b.b1 == 0x1D) {
                    if (arg0->f08 < 0x10) {
                        arg0->f1E0 = D_8010ba78[arg0->f08 + 0x10];
                    } else {
                        arg0->f1E0 = D_8010ba78[arg0->f08 - 0x40];
                    }
                    func_80032b5c(arg0, 0);
                    arg0->y -= 0x708;
                    arg0->f25E -= 0x708;
                    arg0->f1A2++;
                    arg0->f34 = arg0->f1B4 = arg0->x;
                    arg0->f38 = arg0->f1B6 = arg0->z;
                    arg0->f36 = arg0->y;
                }
                if (arg0->f1E8.b.b1 == 0x31) {
                    arg0->f26F &= 0x7F;
                    arg0->flags &= ~4;
                }
            }
            arg0->f07 += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400);
            break;
        case 4:
            if (!(D_800c76b0.f19A5C & 0x10000000) || (arg0 != D_800c76b0.f19D3C)) {
                if (arg0->f05 == 0x16) {
                    arg0->f05 = 4;
                } else {
                    arg0->f05 = 5;
                }
                arg0->f06 = 0;
                arg0->f07 = 0;
                return;
            }
            arg0->f05 = 0;
            arg0->f06 = 0;
            arg0->f07 = 0;
            return;
    }

    tmp = *arg0->f214;
    if (tmp & 0x4000) {
        func_80077f30(1, (((tmp & 0x2000) >> 13) * 3) + 4, arg0);
        D_800c76b0.f19A7A |= 4;
    }
}
