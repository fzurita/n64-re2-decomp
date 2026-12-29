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
    u16 x;
    u16 y;
} PairU16;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr97c4c;

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[7];
    u8 f10;
    u8 pad11[0x23];
    s16 f34;
    s16 f36;
} S_bf98;

typedef struct {
    u8 f0;
    u8 pad1[3];
} Slot97c4c;

typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x9612];
    Slot97c4c slots[1];
} S_c76b0;

typedef struct {
    u8 pad0[0x204];
    s32 f204;
} S_df6b0;

extern s32 func_80043988(s32, Spr97c4c *, s32, s32);
extern void func_800478ac(Spr97c4c *, u32, u32);
extern void func_800478b8(Spr97c4c *, u32, u32);
extern void func_800479bc(Spr97c4c *, s32, s32);

extern u32 D_800c52dc;
extern S_c76b0 D_800c76b0;
extern S_df6b0 D_800df6b0;
extern S_bf98 D_8012bf98;
extern s32 D_8012f530;
extern PairU16 D_80131400[];

void func_80097c4c(void) {
    u32 alt = D_800c52dc + 0x3C004;
    u32 base = D_800c52dc + 0x3BB64;
    Spr97c4c *spr;
    Spr97c4c *p;
    u32 cnt;
    u16 cnt2;
    S_bf98 *bf;
    u32 item;
    s32 x, y;
    u32 slot_type;

    if (base < alt) {
        base = alt;
    }
    spr = (Spr97c4c *)(base + 0x640);
    cnt = 7;
    bf = &D_8012bf98;
    item = bf->f8;
    x = bf->f34 - 52;
    y = bf->f36 - 41;
    slot_type = D_800c76b0.slots[item].f0;
    if (bf->f10 == 1) {
        cnt = 6;
        x = bf->f34;
        spr = (Spr97c4c *)(base + 0x654);
    }
    cnt2 = cnt;
    do {
        cnt--;
        func_800478b8(spr++, (u16)(D_80131400[cnt].x + x), (u16)(D_80131400[cnt].y + y));
    } while (cnt >= 3U);
    p = spr;
    do {
        cnt2--;
        p--;
        D_800df6b0.f204 = func_80043988(D_800df6b0.f204, p, 0, 0);
    } while (cnt2 >= 3U);
    func_800478b8(spr, (u16)(D_80131400[1].x + x), (u16)(D_80131400[1].y + y));
    spr->fC = &D_8012f530;
    spr->fA = 0x200;
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, spr, 0, 0);
    spr++;
    if (slot_type != 0) {
        func_800478b8(spr, (u16)(D_80131400[0].x + x), (u16)(D_80131400[0].y + y));
        func_800479bc(spr, 80, 30);
        if (slot_type == 2) {
            item--;
        }
    } else {
        func_800478b8(spr, (u16)(D_80131400[0].x + x + 20), (u16)(D_80131400[0].y + y));
        func_800479bc(spr, 40, 30);
    }
    func_800478ac(spr, (item & 1) * 40, (u16)((item >> 1) * 30));
    spr->fC = &D_8012f530;
    spr->fA = 0x200;
    if (bf->f8 != 0x80) {
        D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, spr, 0, 0);
    }
}
