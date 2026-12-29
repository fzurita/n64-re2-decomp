typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct {
    u16 f0;
    u16 f2;
    u8 f4[0xC];
    u8 f10[0x10];
} Cam83c14;

typedef struct {
    u8 pad0[0x24];
    Cam83c14 *f24;
} Sub83c14;

typedef struct {
    u8 pad0[0x1827C];
    Sub83c14 *f1827C;
    u8 pad1[0x14];
    s32 f18294;
    u8 pad2[0x9364];
    s16 f215FC;
} S_800c76b0;

extern void func_80026980(s32);
extern void func_80027148(s32);
extern void func_800428e0(s32);
extern void func_80062cfc(s32);
extern void func_80075878(void *, void *);
extern void func_800828ac(void *, void *);
extern s32 func_80083cec(s32);
extern s32 func_80083f88(void);
extern S_800c76b0 D_800c76b0;

void func_80083c14(s32 arg0) {
    S_800c76b0 *g = &D_800c76b0;

    func_80027148(arg0);
    g->f18294 = func_80083cec(arg0);
    if (g->f1827C != (void *)0) {
        func_800828ac(g->f1827C->f24[g->f215FC].f4, g->f1827C->f24[g->f215FC].f10);
        func_80075878(g->f1827C->f24[g->f215FC].f4, g->f1827C->f24[g->f215FC].f10);
        func_800428e0(g->f1827C->f24[g->f215FC].f2 >> 7);
    }
    func_80026980(func_80083f88());
    func_80062cfc(0);
}
