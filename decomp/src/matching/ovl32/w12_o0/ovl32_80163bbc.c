#include "common.h"
typedef struct { s16 vx, vy, vz; } SVECTOR;
typedef struct { u8 pad0[0x38]; u8 mat[0x16]; u16 f4E; u8 pad50[2]; u16 f52; u8 pad54[2]; u16 f56; u8 pad58[0x120]; } Part;
typedef struct { u8 pad0[0x66]; s16 f66; u8 pad68[0x1CC]; Part *f234; } Work;
typedef struct { u8 pad0[0x19A4E]; u16 f19A4E; u8 pad19A50[2]; u16 f19A52; u8 pad19A54[2]; u16 f19A56; } GState;
extern s32 func_80033604(void);
extern void func_80037780(s32, s16, void *, SVECTOR *);
extern GState D_800c76b0;
void ovl32_80163bbc(Work *arg0) {
    SVECTOR sp10;
    Part *p = &arg0->f234[2];
    sp10.vx = D_800c76b0.f19A4E - p->f4E;
    sp10.vy = D_800c76b0.f19A52 - p->f52;
    sp10.vz = D_800c76b0.f19A56 - p->f56;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vx += 0x320;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2710) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vx -= 0x320;
    sp10.vz -= 0x264;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz += 0x4C8;
    sp10.vy = (s16)(sp10.vy + 0x100) - ((func_80033604() & 0xFF) * 2);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz - 0x364) + ((func_80033604() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((func_80033604() & 0xFF) * 2);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz + 0x100) - ((func_80033604() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((func_80033604() & 0xFF) * 2);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
}
