typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Ent96c8c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Info96c8c;

typedef struct {
    u8 pad0[0x38];
    s16 f38;
    s16 f3A;
} S_8012bf98;

extern void func_8004786c(Ent96c8c *, s32, s32, s32);
extern void func_800478ac(Ent96c8c *, u8, u8);
extern void func_800479bc(Ent96c8c *, u8, u8);
extern void func_80047b04(Ent96c8c *, s32);
extern u32 D_800c52dc;
extern S_8012bf98 D_8012bf98;
extern s32 D_8012f530;
extern Info96c8c D_80131214[];

void func_80096c8c(void) {
    u32 alt = D_800c52dc + 0x3C004;
    u32 base = D_800c52dc + 0x3BB64;
    Ent96c8c *p;
    s32 i;
    S_8012bf98 *g;

    if (base < alt) {
        base = alt;
    }
    p = (Ent96c8c *)(base + 0x758);
    g = &D_8012bf98;
    i = 17;
    do {
        i--;
        func_80047b04(p, 0);
        func_8004786c(p, 0x80, 0x80, 0x80);
        func_800478ac(p, D_80131214[i].f0, D_80131214[i].f1);
        func_800479bc(p, D_80131214[i].f2, D_80131214[i].f3);
        p->fC = &D_8012f530;
        p->fA = 0;
        p++;
    } while (i != 0);
    g->f38 = 7;
    g->f3A = 0xAA;
}
