#include "common.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x8];
    MATRIX f08;
    u8 pad28[0x24];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64[3];
    u8 pad6A[0x1CA];
    Part *f234;
} Work;

typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64[3];
    u8 pad6A[0x1CA];
    Part *f234;
} Work2;

typedef struct {
    u8 pad0[0x14];
    MATRIX mtx;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    Part *parts;
} EnemyWork;

typedef struct {
    u8 pad0[0x14];
    s16 m[3][3];
    s16 pad26;
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    Part *parts;
} EWork;

extern void func_80040e58(void *, void *);
extern void func_800424ec(void *, void *, void *);

void ovl16_80162ac8(EWork *arg0, s32 arg1) {
    MATRIX sp10;
    Part *p;
    void *m;

    m = &arg0->m;
    p = arg0->parts;
    func_80040e58(arg0->rot, m);
    func_800424ec(m, &p->f08, &sp10);
    p = &p[arg1 * 4 + 16];
    func_800424ec(&sp10, &p[-2].f08, &sp10);
    func_800424ec(&sp10, &p[-1].f08, &sp10);
    func_800424ec(&sp10, &p[0].f08, &sp10);
    arg0->x -= sp10.t[0] - p->f4C;
    arg0->z -= sp10.t[2] - p->f54;
}
