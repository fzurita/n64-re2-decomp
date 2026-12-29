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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[9];
    u8 fB;
    u8 padC[6];
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[4];
    u8 f1E;
    u8 pad1F[3];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} Ent3c61c;

extern void func_80038a20(u32, s32, void *, s16 *);
extern void func_800609e0(VECTOR *, s16, SVECTOR *, u32);
extern void func_80077adc(u32, VECTOR *);

extern s32 D_800e9028;
extern Ent3c61c *D_800ebb94;

void func_8003c61c(void) {
    VECTOR pos;
    SVECTOR tbl[2] = {
        { -2000, 0, 1000, 500 },
        { -1000, 0, 500, 250 },
    };
    u16 off;

    switch (D_800ebb94->f12) {
        case 0:
            {
                s32 idx;
                idx = D_800ebb94->f1E - 12;
                pos.vx = D_800ebb94->f34;
                pos.vy = D_800ebb94->f36;
                pos.vz = D_800ebb94->f38;
                D_800ebb94->f18 = 0x8400;
                D_800ebb94->f0 = 0;
                D_800ebb94->f1 = 47;
                off = idx * 0xA00;
            }
            if (D_800ebb94->f1E == 12) {
                func_80077adc(0x01110001, &pos);
                func_800609e0(&pos, D_800ebb94->f22, &tbl[D_800ebb94->f1E - 12], 0x10020009);
                pos.vy += 900;
                func_800609e0(&pos, D_800ebb94->f22, &tbl[D_800ebb94->f1E - 12], 0x10020009);
            } else {
                func_80077adc(0x01140001, &pos);
            }
            if (D_800ebb94->fB == 0xFF) {
                D_800ebb94->f36 -= 470;
            }
            func_80038a20((off + 0x1700) | 0x031F0000, 0, &D_800e9028, &D_800ebb94->f34);
            func_80038a20((off + 0x1F00) | 0x040C0000, 0, &D_800e9028, &D_800ebb94->f34);
            func_80038a20((off + 0x1700) | 0x041D0000, 0, &D_800e9028, &D_800ebb94->f34);
            D_800ebb94->f12 = 1;
            break;
        case 1:
            D_800ebb94->f12 = 2;
            break;
        case 2:
            D_800ebb94->f12 = 3;
            break;
        case 3:
            D_800ebb94->f12 = 4;
            break;
        case 4:
            if (D_800ebb94->fB == 0xFF) {
                D_800ebb94->f36 -= 600;
            }
            func_80038a20(0x04152700, 0, &D_800e9028, &D_800ebb94->f34);
            {
                Ent3c61c *p = D_800ebb94;
                p->f1 = 0;
                p->f0 = 0;
                p->f18 = 0;
            }
            break;
    }
}
