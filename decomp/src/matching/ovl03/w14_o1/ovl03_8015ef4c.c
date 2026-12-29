typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 r, g, b;
    u8 pad03[7];
    s16 w;
    u8 pad0C[0x1C];
} Sprt28;

typedef struct {
    u8 pad0[0xA];
    s16 f0A;
    u8 pad0C[8];
} Sub14;

typedef struct {
    u8 pad0[7];
    u8 f07;
    u8 pad08[3];
    u8 f0B;
    u8 pad0C[0x10];
    Sub14 sub[40][2];
} Ovl03Menu;

typedef struct {
    u8 pad0[0x204];
    void *f204;
    u8 pad208[0x330];
    u8 f538;
} GlobalDF6B0;

typedef struct {
    u8 pad0[0x1962];
    u8 f1962;
} GlobalE76B0;

extern void *func_80043988(void *, void *, s32, s32);
extern GlobalDF6B0 D_800df6b0;
extern GlobalE76B0 D_800e76b0;
extern u16 ovl03_D_80160c08[];
extern Ovl03Menu ovl03_D_80160c1c;
extern Sprt28 ovl03_D_80160c38[];

void ovl03_8015ef4c(s32 arg0) {
    u32 i;
    u32 j;
    s32 sel;
    Sprt28 *sp;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 1; j++) {
            sp = &ovl03_D_80160c38[ovl03_D_80160c08[i] + j];
            sp->r = sp->g = sp->b = ((Ovl03Menu *)((u8 *)ovl03_D_80160c38 - 0x1C))->f0B;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            ovl03_D_80160c1c.sub[20 + j][D_800df6b0.f538].f0A = 0;
            ovl03_D_80160c1c.sub[16 + j][D_800df6b0.f538].f0A = 0;
            ovl03_D_80160c1c.sub[12 + j][D_800df6b0.f538].f0A = 0;
            ovl03_D_80160c1c.sub[10 + j][D_800df6b0.f538].f0A = 0;
            sel = (D_800e76b0.f1962 >> 2) & 3;
        } else {
            ovl03_D_80160c1c.sub[20 + j][D_800df6b0.f538].f0A = 0x100;
            ovl03_D_80160c1c.sub[16 + j][D_800df6b0.f538].f0A = 0x100;
            ovl03_D_80160c1c.sub[12 + j][D_800df6b0.f538].f0A = 0x100;
            ovl03_D_80160c1c.sub[10 + j][D_800df6b0.f538].f0A = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.sub[30][D_800df6b0.f538].f0A = 0;
            } else {
                ovl03_D_80160c1c.sub[30 + j][D_800df6b0.f538].f0A = 0x100;
            }
            sel = 3;
        }
    }
    {
        Ovl03Menu *m;
        sp = &ovl03_D_80160c38[ovl03_D_80160c08[sel + 2]];
        m = (Ovl03Menu *)((u8 *)ovl03_D_80160c38 - 0x1C);
        sp->r = sp->g = sp->b = m->f0B + m->f07;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            void *ot = D_800df6b0.f204;
            u32 da = (u32)&D_800e76b0 ^ (u32)&ovl03_D_80160c1c;
            u32 db = da ^ (u32)&D_800df6b0;
            da ^= db;
            D_800df6b0.f204 = func_80043988(ot, &ovl03_D_80160c38[ovl03_D_80160c08[i] + j], 0, 0);
        }
    }
    for (j = 0; j < 1; j++) {
        D_800df6b0.f204 = func_80043988(D_800df6b0.f204, &ovl03_D_80160c38[ovl03_D_80160c08[((D_800e76b0.f1962 >> 2) & 3) + 2] + j], 0, 0);
    }
}
