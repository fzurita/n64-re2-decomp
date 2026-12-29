typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 f_0x0;
    u8 pad_04;
    u8 f_0x5;
    u8 f_0x6;
    u8 f_0x7;
    u8 f_0x8;
    u8 pad_09[0x1F];
    union {
        struct {
            s32 x;
            s32 y;
            s32 z;
        } w;
        struct {
            u16 x_hi;
            u16 x_lo;
            u16 y_hi;
            u16 y_lo;
            u16 z_hi;
            u16 z_lo;
        } h;
    } pos;
    u16 f_0x34;
    u16 f_0x36;
    u16 f_0x38;
    u8 pad_3A[0x168];
    u8 f_0x1A2;
    u8 pad_1A3[0x11];
    u16 f_0x1B4;
    u16 f_0x1B6;
    u8 pad_1B8[0x28];
    u16 f_0x1E0;
    u8 pad_1E2[2];
    s16 f_0x1E4;
    u8 pad_1E6[2];
    s8 f_0x1E8;
    u8 f_0x1E9;
    s8 f_0x1EA;
    u8 pad_1EB[9];
    s16 f_0x1F4;
    u8 pad_1F6[0x36];
    s32 f_0x22C;
    s32 f_0x230;
    u8 pad_234[0x2A];
    s16 f_0x25E;
    u8 pad_260[0xF];
    u8 f_0x26F;
} Obj7E92C;

typedef struct {
    u8 pad_0[0x19A5C];
    s32 f_0x19A5C;
    u8 pad_19A60[0x1A];
    u16 f_0x19A7A;
    u8 pad_19A7C[0x2C0];
    Obj7E92C *f_0x19D3C;
} SysC76B0;

extern void func_80032b5c(Obj7E92C *, s32);
extern void func_800667d4(void *, s32, s32, s32);
extern s16 func_80069f1c(void *, s32, s32, s32);
extern void func_80077f30(s32, s32, Obj7E92C *, s32);
extern s32 func_80089d54(Obj7E92C *, s32, s32, s32);
extern SysC76B0 D_800c76b0;
extern u16 D_8010bab8[];

void func_8007e92c(Obj7E92C *arg0) {
    s32 y;
    switch (arg0->f_0x7) {
    case 0:
        arg0->f_0x7 = 1;
        arg0->f_0x1E8 = 7;
        arg0->f_0x1EA = 7;
        arg0->f_0x1E9 = 0;
        arg0->f_0x0 |= 4;
    case 1:
        func_80089d54(arg0, arg0->f_0x22C, arg0->f_0x230, 0x200);
        if (arg0->f_0x8 == 0x45 || arg0->f_0x8 == 0x4F) {
            if (arg0->f_0x1E9 == 0x1D) {
                arg0->f_0x7 = 2;
            }
        } else {
            if (arg0->f_0x1E9 == 0xE) {
                arg0->f_0x7 = 2;
            }
        }
        break;
    case 2:
        arg0->f_0x7 = 3;
        arg0->f_0x1E8 = 8;
        arg0->f_0x1E9 = 0;
        arg0->f_0x1EA = 0;
        arg0->f_0x1F4 = 0;
        arg0->f_0x26F |= 0x80;
        if (arg0->f_0x8 < 0x10) {
            arg0->f_0x1E0 = D_8010bab8[arg0->f_0x8 + 0x10];
        } else {
            arg0->f_0x1E0 = D_8010bab8[arg0->f_0x8 - 0x40];
        }
        arg0->f_0x1E4 = 0;
        func_80032b5c(arg0, 0);
        {
            s32 y = arg0->pos.w.y;
            u16 x_lo, z_lo, y_lo;
            arg0->f_0x1F4 = 5;
            x_lo = arg0->pos.h.x_lo;
            z_lo = arg0->pos.h.z_lo;
            arg0->pos.w.y = y + 0x226;
            arg0->f_0x1A2--;
            y_lo = arg0->pos.h.y_lo;
            arg0->f_0x1B4 = x_lo;
            arg0->f_0x34 = x_lo;
            arg0->f_0x1B6 = z_lo;
            arg0->f_0x38 = z_lo;
            arg0->f_0x36 = y_lo;
        }
    case 3:
        arg0->pos.w.y += arg0->f_0x1F4++ * 0x1E;
        arg0->f_0x25E = func_80069f1c(&arg0->pos, 0x190, 0x8000, 1);
        {
            u16 x = arg0->pos.h.x_lo;
            u16 z = arg0->pos.h.z_lo;
            u16 y = arg0->pos.h.y_lo;
            arg0->f_0x1B4 = x;
            arg0->f_0x34 = x;
            arg0->f_0x1B6 = z;
            arg0->f_0x38 = z;
            arg0->f_0x36 = y;
        }
        arg0->f_0x1A2 = arg0->pos.w.y / -1800;
        func_800667d4(&arg0->pos, 0x190, 1 << (arg0->pos.w.y / -1800), 0x8000);
        func_80089d54(arg0, arg0->f_0x22C, arg0->f_0x230, 0x200);
        if (arg0->f_0x25E - 0x12C < arg0->pos.w.y) {
            arg0->f_0x7 = 4;
        }
        break;
    case 4:
        arg0->f_0x7 = 5;
        arg0->f_0x1E8 = 9;
        if ((arg0->f_0x6 & 0xC) >= 5) {
            arg0->f_0x1E8 = 7;
        }
        {
            s32 f;
            y = arg0->f_0x25E;
            f = arg0->f_0x26F;
            arg0->f_0x1E9 = 4;
            arg0->f_0x1EA = 7;
            f &= 0x7F;
            arg0->f_0x26F = f;
            arg0->pos.w.y = y;
            arg0->f_0x0 &= ~4;
            func_80077f30(1, 4, arg0, y);
        }
        D_800c76b0.f_0x19A7A |= 4;
    case 5:
        arg0->f_0x1A2 = arg0->pos.w.y / -1800;
        arg0->f_0x7 += func_80089d54(arg0, arg0->f_0x22C, arg0->f_0x230, 0x200);
        break;
    case 6:
        if (!(D_800c76b0.f_0x19A5C & 0x10000000) || (arg0 != D_800c76b0.f_0x19D3C)) {
            if (arg0->f_0x5 == 0x17) {
                arg0->f_0x5 = 4;
            } else {
                arg0->f_0x5 = 5;
            }
            arg0->f_0x6 = 0;
            arg0->f_0x7 = 0;
            return;
        }
        arg0->f_0x5 = 0;
        arg0->f_0x6 = 0;
        arg0->f_0x7 = 0;
        if (((u32)arg0 << 1) & 1U) { y = arg0->f_0x0; arg0->f_0x0 = y; }
        break;
    }
}
