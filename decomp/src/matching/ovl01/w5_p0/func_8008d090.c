typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef struct { u8 f0; u8 f1; u8 f2; u8 f3; } Inv8d090;
typedef struct { u8 pad0[0x21818]; Inv8d090 f21818[16]; } S_800c76b0;
typedef struct { u8 f0; u8 pad1[3]; u8 *f4; } Item8d090;
extern void func_8008c33c(s32, s32);
extern s32 func_8008c51c(s32);
extern void func_8008c568(void);
extern S_800c76b0 D_800c76b0;
extern u8 D_8012bfa0;
extern Item8d090 D_8012ffa8[];
void func_8008d090(void) {
    Item8d090 *tbl = D_8012ffa8;
    S_800c76b0 *g = &D_800c76b0;
    Item8d090 *item = &tbl[g->f21818[D_8012bfa0].f0];
    u32 amt = item->f0;
    s32 slot = func_8008c51c(*item->f4);
    if (amt < g->f21818[slot].f1) {
        g->f21818[slot].f1 -= amt;
    } else {
        amt = g->f21818[slot].f1;
        g->f21818[slot].f0 = 0;
        func_8008c568();
    }
    func_8008c33c(D_8012bfa0, D_800c76b0.f21818[D_8012bfa0].f1 + amt);
}
