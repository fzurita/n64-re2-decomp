typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 raw[8];
} Unaligned8;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;

typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 pad3[5];
} Entry8;

typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 f03;
    u8 pad4[4];
    s8 f08;
    s8 f09;
    u8 padA[2];
    s16 f0C;
    s16 f0E;
    u8 pad10[0x10];
    u8 f20;
    u8 f21;
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
    u8 pad3C[0x34];
    Entry8 *f70;
} ObjEbb94;

typedef struct {
    u8 pad0[0x19A4C];
    s32 f19A4C;
    s32 f19A50;
    s32 f19A54;
} G800c76b0;

extern s32 func_80033604(void);
extern void func_80038a20(s32, s32, void *, s16 *);
extern s32 func_800609e0(VECTOR *, s32, Unaligned8 *, s32);
extern s32 func_80069f1c(VECTOR *, s32, s32, s32);
extern s32 func_80074d64(s32, s32);
extern Unaligned8 D_800b879c;
extern G800c76b0 D_800c76b0;
extern s32 D_800e9028;
extern ObjEbb94 *D_800ebb94;
extern s32 D_8011270c;
extern u8 D_80131781;

void func_8003e6f0(void) {
    VECTOR pos;
    Unaligned8 buf = D_800b879c;
    s32 hit;
    s32 y;

    D_80131781 = 1;
    D_800ebb94->f02--;
    if (D_800ebb94->f02 == 0) {
        D_800ebb94->f09 = -10;
    }
    if (D_800ebb94->f03 != 0) {
        if (D_800ebb94->f02 == 3) {
            func_80038a20(0x040C2000, 0, &D_800e9028, &D_800ebb94->f34);
            if (hit == 2) {
                func_80038a20(((((u8)func_80033604() % 5U) & 0xFF) * 100 + 0x2100) | 0x05060000, 0, &D_800e9028, &D_800ebb94->f34);
            }
        }
        return;
    }
    pos.x = D_800ebb94->f34;
    pos.y = D_800ebb94->f36;
    pos.z = D_800ebb94->f38;
    hit = 0;
    y = func_80074d64(D_800ebb94->f34, D_800ebb94->f34);
    if (y != 0 && y < D_800ebb94->f36) {
        D_800ebb94->f3A = (D_800ebb94->f3A * 65) / 100;
        func_80038a20(0x030F2000, hit, &D_800e9028, &D_800ebb94->f34);
        hit = 3;
    }
    if (func_800609e0(&pos, D_800ebb94->f22, &buf, 0x20010) != 0) {
        D_800c76b0.f19A4C = D_800ebb94->f34;
        D_800c76b0.f19A50 = D_800ebb94->f36;
        D_800c76b0.f19A54 = D_800ebb94->f38;
        hit = 2;
    }
    if (func_80069f1c(&pos, 2, 0x2000, 0) < pos.y) {
        hit = 1;
    }
    if (D_8011270c != 0) {
        D_800ebb94->f3A = (D_800ebb94->f3A * 70) / 100;
        hit = 1;
    }
    if (hit != 0) {
        D_800ebb94->f08 = D_800ebb94->f0C = 0;
        D_800ebb94->f09 = 0;
        D_800ebb94->f21 = 12;
        { u8 *t = (u8 *)D_800ebb94->f70 + (D_800ebb94->f21 << 3); D_800ebb94->f20 = t[2]; }
        D_800ebb94->f0E = 20;
        D_800ebb94->f02 = 6;
        D_800ebb94->f03 = 1;
    }
}
