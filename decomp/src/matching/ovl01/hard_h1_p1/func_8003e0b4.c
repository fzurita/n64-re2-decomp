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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[5];
} Anim3e0b4;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[4];
    u16 f6;
    u8 pad8;
    u8 f9;
    u8 padA[4];
    u16 fE;
    u8 pad10[0x10];
    u8 f20;
    u8 f21;
    u16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
    u8 pad3C[0x34];
    u8 (*f70)[8];
} Ent3e0b4;

extern u32 func_80033604(void);
extern void func_80038a20(u32, s16, void *, s16 *);
extern s32 func_8004d79c(s16 *, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern s32 func_80069f1c(VECTOR *, s32, s32, s32);
extern s32 func_80074d64(s16, s16);

extern s32 D_800e9028;
extern Ent3e0b4 *D_800ebb94;

#define SET_ANIM(id) \
    D_800ebb94->f21 = (id); \
    _t70 = (Anim3e0b4 *)D_800ebb94->f70; \
    _t70 += D_800ebb94->f21; \
    D_800ebb94->f20 = _t70->f2;

static __inline__ s16 sub_s16(u16 a, s32 b) {
    return a - b;
}

static __inline__ s16 add_s16(u16 a, s32 b) {
    return a + b;
}

void func_8003e0b4(void) {
    VECTOR vec;
    s32 y;
    Anim3e0b4 *_t70;

    if (D_800ebb94->f21 == 10) {
        SET_ANIM(6);
    }
    if (func_8004d79c(&D_800ebb94->f34, 150, 1 << (s16)(D_800ebb94->f36 / -1800)) != 0) {
        if (y == 2) {
            func_80052d10(4, 120, 20, 0);
        }
        SET_ANIM(11);
        {
            Ent3e0b4 *p = D_800ebb94;
            p->f1 = 0;
            p->f0 = 0;
            p->f6 = 0x1000;
        }
        D_800ebb94->fE = 0;
        D_800ebb94->f9 = 0;
        {
            u32 a = (D_800ebb94->f3A + ((func_80033604() & 7) << 7)) | 0x1A000000;
            u32 r = func_80033604();
            func_80038a20(a, sub_s16(D_800ebb94->f22, (u8)((u8)r % 10) * 12 - 624), &D_800e9028, &D_800ebb94->f34);
        }
        {
            u32 a = (D_800ebb94->f3A + ((func_80033604() & 7) << 7)) | 0x1A000000;
            u32 r = func_80033604();
            func_80038a20(a, add_s16(D_800ebb94->f22, (u8)((u8)r % 10) * 12 + 3472), &D_800e9028, &D_800ebb94->f34);
        }
    } else {
        D_800ebb94->f6 += 120;
        y = func_80074d64(D_800ebb94->f34, D_800ebb94->f38);
        if (y != 0 && y < D_800ebb94->f36) {
            SET_ANIM(11);
            {
                Ent3e0b4 *p = D_800ebb94;
                p->f1 = 0;
                p->f0 = 0;
                p->f6 = 0x1000;
            }
            D_800ebb94->fE = 0;
            D_800ebb94->f9 = 0;
        }
        vec.vx = D_800ebb94->f34;
        vec.vy = D_800ebb94->f36;
        vec.vz = D_800ebb94->f38;
        y = func_80069f1c(&vec, 2, 0x2000, 1);
        if (y < D_800ebb94->f36) {
            SET_ANIM(8);
            {
                Ent3e0b4 *p = D_800ebb94;
                p->f1 = 0;
                p->f0 = 0;
            }
            D_800ebb94->fE = 0;
            D_800ebb94->f9 = 0;
            D_800ebb94->f36 = y;
        }
    }
}
