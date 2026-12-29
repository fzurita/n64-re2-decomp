typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x20F55];
    u8 f20F55;
} GlobalC76B0;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 pad03[0xE];
    u8 f11;
    u8 f12;
    u8 f13;
    u8 pad14[5];
    u8 f19;
    u8 pad1A[0x5C - 0x1A];
    s16 f5C;
} S_12bf98;

extern void func_80004cfc(u32, u8 *, s32, void *);
extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern u8 *func_800479c8(u8 *, void *, u32, s32);
extern void func_8004cd88(s32);
extern void func_8006c070(s32);
extern void func_80077adc(s32, s32);
extern u32 func_8008c05c(s32);
extern s32 func_8008c3a0(void);
extern void func_800946f0(void);
extern void func_80095c34(void);
extern void func_800969a4(void);
extern void func_80096d90(void);
extern void func_80096e74(s32);
extern void func_80096f68(s32);
extern void func_80097174(void);
extern void func_800978a4(void);
extern void func_80097c4c(void);
extern void func_800981d8(s32);
extern void func_800986a4(s32);
extern void func_800988a4(s32);
extern void func_80098c08(u8 *);
extern void func_80098f08(void);

extern s32 D_800ba0fc;
extern u8 *D_800c52dc;
extern GlobalC76B0 D_800c76b0;
extern u16 D_8012bec0[];
extern S_12bf98 D_8012bf98;
extern u16 D_8012f5e0[];
extern s32 D_8012fa38;
extern u8 D_8012fe04;
extern u8 *D_8013a390;

void func_800948ac(void) {
    S_12bf98 *m = &D_8012bf98;

    if (D_800c76b0.f20F55 < 104) {
        u8 *ptr;
        m->f00 = 1;
        m->f01 = 2;
        m->f19 = 0;
        ptr = func_800479c8(D_800c52dc + 0x44800, &D_8012fa38, D_8012f5e0[D_800c76b0.f20F55], 1);
        D_8013a390 = ptr;
        func_80004cfc(D_8012bec0[D_800c76b0.f20F55], ptr, 0, &D_800ba0fc);
        if (D_800c76b0.f20F55 >= 14 && D_800c76b0.f20F55 <= 19) {
            func_80004cfc(D_8012bec0[D_800c76b0.f20F55 + 86], D_8013a390 + 0x4B0, 0, &D_800ba0fc);
        }
        func_800986a4(1);
        func_80096e74(0);
        func_800274f8(0x200, -0x1800, 7, 1);
        do {
            func_8004cd88(1);
            func_80096d90();
            func_800978a4();
            func_80097c4c();
            func_800981d8(func_8008c3a0());
            func_800969a4();
            func_80096f68(0);
            func_80097174();
            func_80095c34();
            func_800988a4(1);
        } while (func_8002767c(0) == 0);
    } else {
        u32 v = func_8008c05c(D_800c76b0.f20F55 - 104);
        u8 *b;
        u8 *a;
        m->f11 = v >> 3;
        m->f12 = v & 7;
        m->f13 = 0;
        m->f19 = 1;
        if ((u8)(D_800c76b0.f20F55 - 129) < 16) {
            u8 one = 1 | (((u32)m << 1) & 1U);
            m->f11 = 3;
            m->f12 = v;
            D_8012fe04 = one;
        } else {
            D_8012fe04 = 0;
        }
        func_800946f0();
        func_800274e4(2, 1);
        b = D_800c52dc + 0x3C004;
        a = D_800c52dc + 0x3BB64;
        if (a < b) {
            a = b;
        }
        func_80098c08(a + 0xA64);
        m->f5C = 312;
        m->f00 = 1;
        m->f01 = 4;
        m->f02 = 3;
        func_800274f8(0x200, -0x1800, 7, 1);
        do {
            func_8004cd88(1);
            func_80098f08();
        } while (func_8002767c(0) == 0);
        func_80077adc(0x04080000, 0);
    }
    func_8006c070(1);
}
