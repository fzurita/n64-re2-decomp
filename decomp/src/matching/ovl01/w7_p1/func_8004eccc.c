typedef unsigned char u8;
typedef int s32;

typedef struct Ent4eccc {
    s32 f0;
    u8 pad4[0x19E];
    u8 f1A2;
    u8 pad1A3[0xDD];
    struct Ent4eccc *f280;
    u8 pad284[0xE4];
} Ent4eccc;

typedef struct {
    u8 pad0[0x20F48];
    Ent4eccc *f20F48;
} S_800c76b0;

extern s32 func_8004eb74(Ent4eccc *, Ent4eccc *);
extern S_800c76b0 D_800c76b0;
extern Ent4eccc D_800e18f8[];

Ent4eccc *func_8004eccc(Ent4eccc *arg0) {
    Ent4eccc *p;

    for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
        if ((p->f0 & 0x101) == 0x101 && arg0->f1A2 == p->f1A2 && arg0->f280 != p && func_8004eb74(arg0, p) != 0) {
            return p;
        }
    }
    return (void *)0;
}
