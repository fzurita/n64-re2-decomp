typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad_0[0xA];
    s16 f_0xA;
    void *f_0xC;
    u8 pad_10[4];
} Spr20;

typedef struct {
    u16 x;
    u16 y;
} Coord4;

typedef struct {
    u8 pad_0[0x18204];
    s32 ot;
    u8 pad_18208[0x1854];
    s32 flags;
} SysC76B0;

typedef struct {
    u8 pad_0[0x204];
    s32 ot;
} SysDF6B0;

typedef struct {
    u8 pad_0[0x10];
    u8 flag_10;
    u8 pad_11[0x2B];
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} SysBF98;

extern s32 func_80043988(s32, void *, s32, s32);
extern void func_800478b8(void *, u16, u16);
extern u8 *D_800c52dc;
extern SysC76B0 D_800c76b0;
extern SysDF6B0 D_800df6b0;
extern SysBF98 D_8012bf98;
extern s32 D_8012f530;
extern Coord4 D_801311b8[];
extern Coord4 D_801311ec[];

void func_800969a4(void) {
    s32 sp10;
    s32 sp14;
    s32 x0, y0;
    Spr20 *p0;
    Spr20 *p1;
    u32 c0;
    u32 c1;

    p0 = (Spr20 *)(D_800c52dc + 0x3BA28);
    p1 = (Spr20 *)(D_800c52dc + 0x3BB2C);
    c0 = 13;
    c1 = 10;
    x0 = D_8012bf98.x0 - 0x33;
    sp10 = D_8012bf98.x1 + x0;
    y0 = D_8012bf98.y0 - 0xD;
    sp14 = D_8012bf98.y1 + y0 + 6;

    do {
        c0--;
        func_800478b8(p0, D_801311b8[c0].x + x0, D_801311b8[c0].y + y0);
        D_800df6b0.ot = func_80043988(D_800df6b0.ot, p0, 0, 0);
        p0++;
    } while (c0 >= 4);

    if (D_8012bf98.flag_10 == 0 && (D_800c76b0.flags & 0x10000000)) {
        do {
            c1--;
            func_800478b8(p1, D_801311ec[c1].x + sp10, D_801311ec[c1].y + sp14);
            D_800c76b0.ot = func_80043988(D_800c76b0.ot, p1, 0, 0);
            p1++;
        } while (c1 >= 3);
    }

    do {
        c0--;
        func_800478b8(p0, D_801311b8[c0].x + x0, D_801311b8[c0].y + y0);
        p0->f_0xC = &D_8012f530;
        p0->f_0xA = 0x400;
        D_800df6b0.ot = func_80043988(D_800df6b0.ot, p0, 0, 0);
        p0++;
    } while (c0 != 0);

    if (D_8012bf98.flag_10 == 0 && (D_800c76b0.flags & 0x10000000)) {
        do {
            c1--;
            func_800478b8(p1, D_801311ec[c1].x + sp10, D_801311ec[c1].y + sp14);
            p1->f_0xC = &D_8012f530;
            p1->f_0xA = 0x400;
            D_800c76b0.ot = func_80043988(D_800c76b0.ot, p1, 0, 0);
            p1++;
        } while (c1 != 0);
    }
}
