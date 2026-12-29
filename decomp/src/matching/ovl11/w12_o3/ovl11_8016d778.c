#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x8];
    u8 f08[0x30];
    u8 f38[0x16];
    u16 f4E;
    u8 pad50[0x6];
    u16 f56;
} Part;

typedef struct {
    u8 pad0[0x14];
    u8 f14[0x52];
    u16 f66;
    u8 pad68[0x140];
    u16 f1A8;
    u8 pad1AA[0x8A];
    Part *f234;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(u32, s16, void *, SVECTOR *);
extern void func_800424ec(void *, void *, void *);
extern void func_8004276c(void *, SVECTOR *, SVECTOR *);
extern s32 D_800e9028;

void ovl11_8016d778(Work *arg0) {
    SVECTOR sp10;
    SVECTOR sp18;
    Part *p;
    void *m;

    m = arg0->f14;
    p = arg0->f234;
    func_800424ec(m, p->f08, p->f38);
    sp10.vx = p->f4E;
    sp10.vy = arg0->f1A8;
    sp10.vz = p->f56;
    sp18.vx = 0x12C;
    sp18.vy = 0;
    sp18.vz = 0;
    func_8004276c(m, &sp18, &sp18);
    sp18.vx += sp10.vx;
    sp18.vy += sp10.vy;
    sp18.vz += sp10.vz;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->f66 - ((func_80033604() & 0xFF) * 4), &D_800e9028, &sp18);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->f66 - (((func_80033604() & 0xFF) * 4) - 0x400), &D_800e9028, &sp18);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->f66 - (((func_80033604() & 0xFF) * 4) - 0x800), &D_800e9028, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->f66 - (((func_80033604() & 0xFF) * 4) - 0xC00), &D_800e9028, &sp10);
}
