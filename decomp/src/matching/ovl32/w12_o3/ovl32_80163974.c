#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x19A4E];
    u16 f19A4E;
    u8 pad19A50[0x2];
    u16 f19A52;
    u8 pad19A54[0x2];
    u16 f19A56;
} GState;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x16];
    u16 f4E;
    u8 pad50[0x2];
    u16 f52;
    u8 pad54[0x2];
    u16 f56;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part *f234;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(u32, s16, void *, SVECTOR *);
extern GState D_800c76b0;

void ovl32_80163974(Work *arg0) {
    SVECTOR sp10;
    Part *p;
    void *m;

    p = &arg0->f234[2];
    sp10.vx = D_800c76b0.f19A4E - p->f4E;
    sp10.vy = D_800c76b0.f19A52 - p->f52;
    sp10.vz = D_800c76b0.f19A56 - p->f56;
    m = &p->f38;
    func_80037780(0x05042710, arg0->f66, m, &sp10);
    func_80037780(((func_80033604() & 0xFF) * 4) | 0x040F1000, arg0->f66, m, &sp10);
    sp10.vx += 0x320;
    func_80037780(0x05042710, arg0->f66, m, &sp10);
    sp10.vx -= 0x320;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz -= 0x32C;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz -= 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz += 0x7F4;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz += 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->f66, m, &sp10);
}
