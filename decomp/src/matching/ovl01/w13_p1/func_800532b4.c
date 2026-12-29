typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GlobalC76B0;

typedef struct {
    u8 pad0[2];
    s8 cx;
    s8 cy;
    u8 pad4[0x2D1];
    s8 f2D5;
    u8 pad2D6[3];
    u8 f2D9;
    u8 f2DA;
    s8 f2DB;
    u8 pad2DC[2];
    u8 f2DE;
    u8 pad2DF[0x31];
    s16 f310;
    s16 f312;
    s16 f314;
    s16 f316;
    u8 f318;
    u8 f319;
    u8 pad31A[4];
    u8 f31E;
} WorkD940;

extern void func_80052bbc(s32, s32);
extern void func_80077adc(u32, s32);
extern GlobalC76B0 D_800c76b0;
extern WorkD940 *D_8010d940;

u8 func_800532b4(void) {
    WorkD940 *w = D_8010d940;
    s32 moved = 0;

    func_80052bbc(0xF000, 0xA02);

    if (D_800c76b0.f19A3C < 0) {
        if (D_800c76b0.f1825C & 0x1000) {
            w->cy--;
            moved = 1;
            if (*(u16 *)&w->cx == 0x901) {
                w->cy = 0;
            }
            if (w->cy < 0) {
                w->cy = 2;
            }
        }
        if (D_800c76b0.f1825C & 0x4000) {
            moved = 1;
            w->cy++;
            if (w->cy >= 3) {
                w->cy = 0;
            }
        }
        if (D_800c76b0.f1825C & 0x8000) {
            w->cx--;
            moved = 1;
            if (w->cx < 0) {
                w->cx = 9;
            }
        }
        if (D_800c76b0.f1825C & 0x2000) {
            moved = 1;
            w->cx++;
            if (w->cx >= 10) {
                w->cx = 0;
            }
        }
        if (moved != 0) {
            func_80077adc(0x02100000, 0);
        }
    }

    w->f2DA += w->f2DB;
    if (w->f2DA == 0x60 || w->f2DA == 0x40) {
        w->f2DB *= -1;
    }

    w->f31E = w->f2DA;
    w->f314 = 0x18;
    w->f310 = w->cx * 0x18 + 0x34;
    w->f312 = w->cy * 0x18 + 0x9A;
    w->f318 = w->cx * 0x18 + 4;
    w->f319 = w->cy * 0x18 + 0x2A - w->f2DE;
    w->f316 = 0x17 - w->f2DE;
    if (w->cx == 9 && w->cy > 0) {
        w->f312 = 0xB2;
        w->f319 = 0x42 - w->f2DE;
        w->f316 = 0x2F - w->f2DE;
    }
    w->f2DE = 0;

    if (D_800c76b0.f18268 & 0x1000) {
        func_80077adc(0x02090000, 0);
        w->f2D9 = w->cx + w->cy * 10;
        if (w->f2D9 == 9) {
            w->f2D9 = 0x1E;
        }
        if (w->f2D9 < 9) {
            w->f2D9++;
        }
        if (w->f2D9 == 0x13) {
            w->f2D9 = 0x1D;
        }
        if (w->f2D9 >= 0x14) {
            w->f2D9--;
        }
        w->f2D5 = 0x10;
    } else {
        w->f2D9 = 0;
    }

    if (D_800c76b0.f18268 & 0x2000) {
        w->f2D9 = 1;
    }
    return w->f2D9;
}
