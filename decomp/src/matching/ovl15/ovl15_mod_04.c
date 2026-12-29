#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    u8 pad0[0x38];
    u8 mat[0x16];
    u16 f4E;
    u8 pad50[2];
    u16 f52;
    u8 pad54[2];
    u16 f56;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad0[0x234];
    Part *f234;
} Work;

extern void func_80037780(s32, s16, void *, SVECTOR *);
extern void func_8004276c(void *, void *, SVECTOR *);
extern s32 D_800e9028;

void ovl15_80165e14(Work *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s32 arg5, void *arg6) {
    SVECTOR sp10;
    Part *p;

    p = &arg0->f234[arg5];
    func_8004276c(&p->mat, arg6, &sp10);
    sp10.vx += p->f4E;
    sp10.vy += p->f52;
    sp10.vz += p->f56;
    func_80037780((arg1 << 24) | (arg2 << 16) | arg3, arg4, &D_800e9028, &sp10);
}
