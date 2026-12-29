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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 w[5];
} Chunk20;

typedef struct {
    s32 w[8];
} Chunk32;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x1A80 - 0x1A60];
        s32 f1A80;
        u8 pad1A84[0x20000 - 0x19A84];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80035b84(void *);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80040cf4(MATRIX *, void *);
extern void func_80040e58(void *, MATRIX *);
extern void func_800416bc(MATRIX *, MATRIX *);
extern void func_80041fe0(void *, MATRIX *);
extern void func_800424ec(void *, void *, MATRIX *);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl11_8016aa90(void *, s32, s32);
extern void ovl11_8016ae0c(void *, s32, s32);

extern GameState D_800c76b0;

void ovl11_80167ebc(u8 *arg0, s32 arg1, s32 arg2) {
    s16 spd[2] = { -0xFA, 0x64 };
    s32 pad[2];
    MATRIX m1;
    MATRIX m2;
    u8 *p;
    s32 cnt;

    if (*(u8 *)(arg0 + 0x2CD) == 1) {
        ovl11_8016ae0c(arg0, arg1, arg2);
        return;
    }
    if (*(u8 *)(arg0 + 0x2CD) == 2) {
        ovl11_8016aa90(arg0, arg1, arg2);
        return;
    }

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        if (D_800c76b0.s18000.f1A80 < 0) {
            *(u8 *)(arg0 + 0x2CD) = 2;
            ovl11_8016aa90(arg0, arg1, arg2);
            return;
        }
        if (*(s16 *)(arg0 + 0x1A8) != 0) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            ovl11_8016ae0c(arg0, arg1, arg2);
            return;
        }
        if (D_800c76b0.s18000.f1A5C & 0x10000000) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            ovl11_8016ae0c(arg0, arg1, arg2);
            return;
        }
        if (!(D_800c76b0.s20000.f1962 & 8)) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            ovl11_8016ae0c(arg0, arg1, arg2);
            return;
        }
        if ((func_80033604() & 3) && *(u8 *)(arg0 + 4) == 3) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            ovl11_8016ae0c(arg0, arg1, arg2);
            return;
        }
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x1D8) = 0;
        *(u16 *)(arg0 + 0x1DA) = 0;
        *(u16 *)(arg0 + 0x1DC) = 0;
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(s8 *)(arg0 + 0x207) = 0;
        { s32 f = *(u16 *)(arg0 + 0x26C) & 0x20; f = (f > 0); *(s32 *)(arg0 + 0x1E8) = ((4 - f) << 24) + 0x300; }
        *(s16 *)(arg0 + 0x1E0) = spd[(*(u16 *)(arg0 + 0x26C) >> 5) & 1];
        *(s16 *)(arg0 + 0x1E4) = 0;
        func_80032b5c(arg0, 0);
        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(p + 0x130) = 0x40;
        *(s32 *)(p + 0x134) = 0x101030;
        *(u32 *)(p) |= 0x80;
        func_80037780(0x1770, (func_80033604() & 0xFF) * 0x10, p + 0x38, NULL);
        func_80037780((((func_80033604() & 0xFF) + 0x7D0) * 2) | 0x08000000, (func_80033604() & 0xFF) * 0x10, p + 0x38, NULL);
        cnt = (func_80033604() & 3) + 2;
        do {
            cnt--;
            func_80037780(((func_80033604() & 0xFF) + 0xC00) | 0x09020000, (func_80033604() & 0xFF) * 0x10, p + 0x38, NULL);
        } while (cnt != 0);
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18((func_80033604() & 1) ? 0xC : 0xD, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        func_80077d18(9, arg0);
        *(u16 *)(arg0 + 0x2CE) = *(u16 *)(arg0 + 0x25E);
        func_80035b84(arg0);
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        /* fallthrough */
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032b5c(arg0, 0);
        if (*(u8 *)(arg0 + 6) == 2) {
            p = *(u8 **)(arg0 + 0x234);
            func_80040e58(arg0 + 0x1D8, &m1);
            func_80041fe0(p + 8, &m1);
            p += 0x178;
            func_800416bc(&m1, &m2);
            func_80040cf4(&m2, p + 8);
        }
        if (*(u8 *)(arg0 + 0x1E9) != 0 && !(*(u8 *)(arg0 + 0x1E9) & 3)) {
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x1770, (func_80033604() & 0xFF) * 0x10, p + 0x38, arg0 + 0x1E0);
        }
        break;
    case 2:
        p = *(u8 **)(arg0 + 0x234);
        *(u16 *)(arg0 + 0x2B6) &= 0xFFFB;
        *(u8 *)(arg0 + 0x26F) &= 0x7F;
        *(s16 *)(p + 0x2A) = -0xC8;
        *(s16 *)(p + 0x58) = 0;
        *(s16 *)(p + 0x5A) = 0;
        *(s16 *)(p + 0x5C) = 0x400;
        *(s32 *)(arg0 + 0x2C) = *(s16 *)(arg0 + 0x2CE);
        *(u16 *)(arg0 + 0x2B6) |= 1;
        if (*(u8 *)(arg0 + 4) == 3) {
            *(s16 *)(arg0 + 0x1F2) = 0xA;
        }
        *(s16 *)(arg0 + 0x1AA) = 0x2001;
        *(s16 *)(arg0 + 0x136) = 0xC8;
        *(s16 *)(arg0 + 0x138) = 0xC8;
        *(s16 *)(arg0 + 0x12C) = 0xC8;
        *(s16 *)(arg0 + 0x12E) = 0xC8;
        *(s16 *)(arg0 + 0x134) = -0x15E;
        *(s16 *)(arg0 + 0x13A) = 0x15E;
        *(u32 *)(arg0 + 4) = 0x01000000;
        *(u32 *)(arg0) = (*(u32 *)(arg0) & 0xF3FFFFFF) | 0x04000000;
        *(s32 *)(arg0 + 0x1E8) = 0x05000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
        return;
    }

    if (*(u8 *)(arg0 + 6) < 2) {
        p = *(u8 **)(arg0 + 0x234);
        if (*(u8 *)(arg0 + 0x1E9) < 0xA) {
            *(u16 *)(arg0 + 0x1DA) = 0;
            *(u16 *)(arg0 + 0x1D8) -= *(s8 *)(arg0 + 0x207) * 0x10;
            *(u16 *)(arg0 + 0x1DC) += *(s8 *)(arg0 + 0x207) * 0x18;
            (*(s8 *)(arg0 + 0x207))++;
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 0xB && *(u8 *)(arg0 + 0x1E9) < 0x1E) {
            *(u16 *)(arg0 + 0x1D8) += *(s8 *)(arg0 + 0x207) * 8;
            *(u16 *)(arg0 + 0x1DA) -= *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(arg0 + 0x1DC) -= *(s8 *)(arg0 + 0x207) * 2;
            (*(s8 *)(arg0 + 0x207))--;
            (*(s16 *)(arg0 + 0x1F4))++;
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 0x1F && *(u8 *)(arg0 + 0x1E9) < 0x32) {
            *(u16 *)(arg0 + 0x1D8) -= *(s8 *)(arg0 + 0x207) * 4;
            *(u16 *)(arg0 + 0x1DA) += *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(arg0 + 0x1DC) -= *(s8 *)(arg0 + 0x207) * 2;
            (*(s8 *)(arg0 + 0x207))++;
            (*(s16 *)(arg0 + 0x1F4))--;
        }
        {
            func_80040e58(arg0 + 0x1D8, &m1);
            func_80041fe0(p + 8, &m1);
            p += 0x178;
            func_800416bc(&m1, &m2);
            func_80040cf4(&m2, p + 8);
        }
    }
    if (*(u8 *)(arg0 + 0x1E9) == 0x14 && *(u8 *)(arg0 + 6) == 1) {
        u8 *q = *(u8 **)(arg0 + 0x234);
        *(void **)(q + 0x1DC) = arg0 + 0x1B8;
        *(Chunk32 *)(arg0 + 0x1B8) = *(Chunk32 *)(q + 0x38);
        *(s16 *)(arg0 + 0x1F6) = 0xA;
        *(s8 *)(arg0 + 0x206) = 2;
        *(s32 *)(arg0 + 0x1CC) = *(s32 *)(arg0 + 0x28);
        *(s32 *)(arg0 + 0x1D4) = *(s32 *)(arg0 + 0x30);
        {
            u8 *r = *(u8 **)(arg0 + 0x234);
            func_80037780(0x31000, (func_80033604() & 0xFF) * 0x10, r + 0x1B0, NULL);
        }
        func_80077d18(9, arg0);
    }
    if (*(u8 *)(arg0 + 0x1E9) >= 0x14 && *(u8 *)(arg0 + 6) == 1) {
        p = *(u8 **)(arg0 + 0x234);
        *(u32 *)(p + 0x178) |= 0x9000;
        *(u32 *)(p + 0x2F0) |= 0x9000;
        *(u32 *)(p + 0x468) |= 0x9000;
        *(u32 *)(p + 0x5E0) |= 0x9000;
        *(u32 *)(p + 0x758) |= 0x9000;
        *(u32 *)(p + 0x8D0) |= 0x9000;
        *(u32 *)(p + 0xA48) |= 0x9000;
        func_80040e58(arg0 + 0x64, (MATRIX *)(arg0 + 0x14));
        func_800424ec(arg0 + 0x14, p + 8, &m1);
        *(s32 *)(arg0 + 0x1B8) = ((s32 *)&m1)[0];
        *(s32 *)(arg0 + 0x1BC) = ((s32 *)&m1)[1];
        *(s32 *)(arg0 + 0x1C0) = ((s32 *)&m1)[2];
        *(s32 *)(arg0 + 0x1C4) = ((s32 *)&m1)[3];
        *(s32 *)(arg0 + 0x1C8) = ((s32 *)&m1)[4];
        *(s32 *)(arg0 + 0x1D0) = *(s32 *)(p + 0x20) + *(s16 *)(arg0 + 0x2CE);
        if (*(s8 *)(arg0 + 0x206) != 0) {
            *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1F6);
            *(s16 *)(arg0 + 0x1F6) += 5;
            if (*(u8 *)(arg0 + 0x1E9) >= 0x23) {
                *(s16 *)(arg0 + 0x1F6) += 0x32;
            }
        }
        {
            s32 y0 = *(s16 *)(arg0 + 0x2CE) - 0xC8;
            if (y0 - *(s32 *)(p + 0x20) < *(s32 *)(arg0 + 0x2C) && *(s8 *)(arg0 + 0x206) != 0) {
                s32 y1;
                *(s16 *)(arg0 + 0x1F6) = -(*(s16 *)(arg0 + 0x1F6) >> 3);
                y1 = *(s16 *)(arg0 + 0x2CE) - 0x12C;
                *(s32 *)(arg0 + 0x2C) = y1 - *(s32 *)(p + 0x20);
                (*(s8 *)(arg0 + 0x206))--;
                func_80077d18(4, arg0);
            }
        }
    }
}
