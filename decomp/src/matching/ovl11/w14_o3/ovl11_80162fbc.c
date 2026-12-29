typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A7A];
        u16 f1A7A;
        u8 pad1A7C[0xC];
        u8 f1A88;
        u8 pad1A89[0x1F];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x16E];
        u8 f1C22;
        u8 pad1C23[0x4F];
        s16 f1C72;
        u8 pad1C74[0x7B];
        u8 f1CEF;
    } s18000;
} GameState;

typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u32 f1AC;
    u8 pad1B0[0xC0];
    s16 f270;
    u8 pad272[0x1A];
    u32 f28C;
    u32 f290;
    s16 f294;
    u8 pad296[0x20];
    u16 f2B6;
    u8 pad2B8[0x22];
    u8 f2DA;
} Work11;

extern s16 func_80032e74(void *, s32, s32, s32);
extern s32 func_80032f64(void *, s16, s32);
extern s32 func_80032fac(void *, void *, s16, s32);
extern u32 func_80033604(void);
extern GameState D_800c76b0;
extern s32 D_800e1158;

void ovl11_80162fbc(Work11 *arg0) {
    u32 dist = arg0->f28C;
    s16 r1;
    s16 r2;

    r1 = func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x400);
    r2 = func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x200);
    func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x514);
    if (arg0->f2DA == 0) {
        if ((arg0->f290 & 0xC0000000) && (arg0->f290 & 0x3FFFFFFF) < 0x7D0U && func_80032f64(arg0, arg0->f294, 0x100) == 0) {
            arg0->f04 = 0x010E0000;
            return;
        }
        if (arg0->f2DA == 0 && r2 == 0 && dist < 0x7D0U && arg0->f1A2 != D_800c76b0.s18000.f1C22 && D_800c76b0.s18000.f1CEF == 0) {
            arg0->f04 = 0x010E0000;
        }
    }
    if (arg0->f270 & 0xC000) {
        if (arg0->f1AC & 1) {
            arg0->f04 = 0x010A0000;
        }
    }
    if (dist < 0xDACU && r1 != 0) {
        if ((D_800c76b0.s18000.f1A7A & 0x15) && !(func_80033604() & 3)) {
            arg0->f04 = 0x010C0000;
        }
    }
    if (dist < 0x9C4U && r1 != 0) {
        if ((D_800c76b0.s18000.f1A7A & 0x17) && !(func_80033604() & 1)) {
            arg0->f04 = 0x010C0000;
        }
    }
    if (D_800c76b0.s18000.f1A88 != 0xF) {
        if (dist < 0x4B0U && !(D_800c76b0.s18000.f1CEF & 0x80)) {
            if (arg0->f1A2 == D_800c76b0.s18000.f1C22) {
                if (!(arg0->f2B6 & 0x20) && func_80032fac(&arg0->f28, &D_800e1158, arg0->f66 + 0x100, 0x100) == 0) {
                    arg0->f04 = 0x01030000;
                    D_800c76b0.s18000.f1CEF |= 0x80;
                }
                if (!(arg0->f2B6 & 0x40) && func_80032fac(&arg0->f28, &D_800e1158, arg0->f66 - 0x100, 0x100) == 0) {
                    arg0->f04 = 0x01030000;
                    D_800c76b0.s18000.f1CEF |= 0x80;
                }
            }
        }
    } else if (arg0->f2DA == 0 && r2 == 0 && dist < 0x7D0U && D_800c76b0.s18000.f1CEF == 0) {
        arg0->f04 = 0x010E0000;
    }
    if (D_800c76b0.s18000.f1C72 == -0x8000 && r2 == 0 && dist < 0x3E8U) {
        arg0->f04 = 0x01080600;
        arg0->f1AA |= 0x4000;
    }
}
