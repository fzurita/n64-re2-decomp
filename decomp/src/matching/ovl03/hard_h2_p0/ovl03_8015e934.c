typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad03[7];
    s16 f0A;
    u8 pad0C[8];
} Sprite;

typedef struct {
    u8 pad00[7];
    u8 f07;
    u8 pad08[3];
    u8 f0B;
    u8 pad0C[0x10];
    Sprite items[52][2];
} Ovl03Data;

typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
} Ovl03Global;

extern s32 func_80043988(s32, Sprite *, s32, s32);
extern Ovl03Global D_800df6b0;
extern u16 ovl03_D_80160bf8[3];
extern Ovl03Data ovl03_D_80160c1c;
extern s32 ovl03_D_8016150c;

void ovl03_8015e934(s32 arg0) {
    Sprite *it;
    u32 i;
    u32 j;
    u32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            u8 val;
            it = &ovl03_D_80160c1c.items[ovl03_D_80160bf8[i] + j][0];
            val = ovl03_D_80160c1c.f0B;
            it->b = val;
            it->g = val;
            it->r = val;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            switch (ovl03_D_8016150c) {
            case 0:
                ovl03_D_80160c1c.items[14 + j][D_800df6b0.f538].f0A = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.items[8][D_800df6b0.f538].f0A = 0;
                } else {
                    ovl03_D_80160c1c.items[8 + j][D_800df6b0.f538].f0A = 0;
                }
                sel = 0;
                break;
            case 1:
                ovl03_D_80160c1c.items[8 + j][D_800df6b0.f538].f0A = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.items[14][D_800df6b0.f538].f0A = 0;
                } else {
                    ovl03_D_80160c1c.items[14 + j][D_800df6b0.f538].f0A = 0;
                }
                sel = 2;
                break;
            }
            ovl03_D_80160c1c.items[30 + j][D_800df6b0.f538].f0A = 0x100;
        } else {
            ovl03_D_80160c1c.items[8 + j][D_800df6b0.f538].f0A = 0x100;
            ovl03_D_80160c1c.items[14 + j][D_800df6b0.f538].f0A = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.items[30][D_800df6b0.f538].f0A = 0;
            } else {
                ovl03_D_80160c1c.items[30 + j][D_800df6b0.f538].f0A = 0x100;
            }
            sel = 4;
        }
    }
    i = 0;
    {
        u32 idx = ovl03_D_80160bf8[sel >> 1];
        Ovl03Global *g = &D_800df6b0;
        u8 val;
        it = &ovl03_D_80160c1c.items[idx][0];
        val = ovl03_D_80160c1c.f0B + ovl03_D_80160c1c.f07;
        it->b = val;
        it->g = val;
        it->r = val;
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->f204 = func_80043988(g->f204, &ovl03_D_80160c1c.items[ovl03_D_80160bf8[i] + j][0], 0, 0);
                j++;
            } while (0);
        }
        i++;
        if (i < 3) {
            goto loop3;
        }
    }
}
