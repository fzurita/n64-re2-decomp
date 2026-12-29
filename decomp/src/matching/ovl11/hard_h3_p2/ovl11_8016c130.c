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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x19CEF];
    u8 f19CEF;
    u8 pad19CF0[0x19D38 - 0x19CF0];
    u8 *f19D38[32];
} GameState;

extern void func_80032dbc(void *, s32, s32, s32);
extern s32 func_80033160(void *, void *);
extern void func_8003331c(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s16, void *, void *);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);

extern GameState D_800c76b0;
extern u8 ovl11_D_8016e870[4];
extern u8 ovl11_D_8016e874;

void ovl11_8016c130(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    u8 anim[2] = { 0, 3 };
    s16 tbl[2][3] = { { 0, 200, 100 }, { -100, 100, -200 } };
    u8 *p250;

    p250 = *(u8 **)(arg0 + 0x250);

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = (anim[*(u8 *)(arg0 + 5)] << 24) + 0xF00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x1F4) = 0x800;
        *(s8 *)(arg0 + 0x206) = 0;
        func_80032dbc(arg0, *(s32 *)(p250 + 0x28), *(s32 *)(p250 + 0x30), 0x800);
        if (*(u8 *)(arg0 + 5) & 1) {
            *(u16 *)(arg0 + 0x1F4) = 0;
            *(u16 *)(arg0 + 0x66) += 0x800;
        }
        ovl11_D_8016e870[0] = 0xFF;
        ovl11_D_8016e870[1] = 0xFF;
        ovl11_D_8016e870[2] = 0xFF;
        ovl11_D_8016e870[3] = 0xFF;
        ovl11_D_8016e874 = 0;
        func_80077adc(((func_80033604() & 1) << 17) | 0x04000001, arg0 + 0x28);
        *(s16 *)(arg0 + 0x1F6) = 0;
        *(u8 *)(arg0 + 0x25C) |= 0x12;
        /* fallthrough */
    case 1:
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F4);
        func_8003331c(arg0, arg1, arg2, 0);
        *(u16 *)(arg0 + 0x66) -= *(u16 *)(arg0 + 0x1F4);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        *(s32 *)(arg0 + 0x1E8) = (anim[*(u8 *)(arg0 + 5)] + 1) << 24;
        *(u8 *)(arg0 + 6) = 3;
        /* fallthrough */
    case 3:
        if (*(u8 *)(arg0 + 0x1E9) == 0xF) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            sv.vx = tbl[*(u8 *)(arg0 + 5) & 1][0];
            sv.vy = tbl[*(u8 *)(arg0 + 5) & 1][1];
            sv.vz = tbl[*(u8 *)(arg0 + 5) & 1][2];
            {
                s32 a = *(u16 *)(arg0 + 0x66) + ((func_80033604() & 0xFF) * 2);
                s32 b = ((*(u8 *)(arg0 + 5) & 1) << 11) - 0x100;
                func_80037780(0x17D0, a + b, p + 0xBF8, &sv);
            }
            *(s8 *)(arg0 + 0x206) = 0;
        }
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F4);
        func_8003331c(arg0, arg1, arg2, 0);
        *(u16 *)(arg0 + 0x66) -= *(u16 *)(arg0 + 0x1F4);
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        *(s32 *)(arg0 + 0x1E8) = ((anim[*(u8 *)(arg0 + 5)] + 2) << 24) + 0x700;
        *(u8 *)(arg0 + 6) = 5;
        if (*(s8 *)(arg0 + 0x206) != 0) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            sv.vx = tbl[*(u8 *)(arg0 + 5) & 1][0];
            sv.vy = tbl[*(u8 *)(arg0 + 5) & 1][1];
            sv.vz = tbl[*(u8 *)(arg0 + 5) & 1][2];
            {
                s32 a = *(u16 *)(arg0 + 0x66) + ((func_80033604() & 0xFF) * 2);
                s32 b = ((*(u8 *)(arg0 + 5) & 1) << 11) - 0x100;
                func_80037780(0x17D0, a + b, p + 0xBF8, &sv);
            }
        }
        /* fallthrough */
    case 5:
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F4);
        func_8003331c(arg0, arg1, arg2, 0);
        *(u16 *)(arg0 + 0x66) -= *(u16 *)(arg0 + 0x1F4);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        if (*(u8 *)(arg0 + 0x1E9) >= 9 && *(u8 *)(arg0 + 0x1E9) < 0xE) {
            s32 i = 2;
            s16 bits = *(u16 *)(arg0 + 0xE);
            bits <<= 2;
            while (bits != 0) {
                if ((bits & 0x8000) && !((*(s16 *)(arg0 + 0x1F6) >> i) & 1)) {
                    u8 *e = D_800c76b0.f19D38[i];
                    if ((*(u8 *)(e + 8) & 0x10) && *(s16 *)(e + 0x1F2) >= 0) {
                        u16 f = *(u16 *)(e + 0x1AA);
                        if (!(f & 1) && *(u8 *)(e + 0x26F) == 0 && !(*(u16 *)(e + 0x2B6) & 8) && !(f & 0x2000)) {
                            *(u32 *)(e + 4) = 0x01090000;
                            *(s8 *)(e + 0x207) = ~func_80033160(arg0, e) & 1;
                        }
                    }
                }
                i++;
                bits <<= 1;
            }
            *(u16 *)(arg0 + 0x1F6) |= *(u16 *)(arg0 + 0xE);
        }
        break;
    case 6:
        *(u32 *)(arg0 + 4) = 0x01000000;
        D_800c76b0.f19CEF &= 0x7F;
        *(u8 *)(arg0 + 0x25C) &= 0xED;
        *(u32 *)(arg0) &= ~0x1004;
        *(u32 *)(p250) &= ~0x1004;
        break;
    }
}
