#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part *f234;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(u32, s16, void *, SVECTOR *);

void ovl11_80167c88(Work *arg0) {
    SVECTOR sp10;
    Part *p;

    p = arg0->f234;
    sp10.vx = 0x80 - (func_80033604() & 0xFF);
    sp10.vy = 0x80 - (func_80033604() & 0xFF);
    sp10.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, &p[0].f38, &sp10);

    p = arg0->f234;
    sp10.vx = 0x80 - (func_80033604() & 0xFF);
    sp10.vy = 0x80 - (func_80033604() & 0xFF);
    sp10.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x1000) | 0x06000000, arg0->f66, &p[0].f38, &sp10);

    p = arg0->f234;
    sp10.vx = 0x80 - (func_80033604() & 0xFF);
    sp10.vy = 0x80 - (func_80033604() & 0xFF);
    sp10.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x1000) | 0x06000000, arg0->f66, &p[0].f38, &sp10);

    p = arg0->f234;
    sp10.vx = 0x80 - (func_80033604() & 0xFF);
    sp10.vy = 0x80 - (func_80033604() & 0xFF);
    sp10.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0xC18) | 0x06000000, arg0->f66, &p[0].f38, &sp10);

    p = arg0->f234;
    func_80037780(((func_80033604() & 0xFF) * 8) | 0x040C1000, arg0->f66, &p[0].f38, NULL);

    {
        Part *p2;
        p2 = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) * 8) + 0xC18) | 0x06000000, arg0->f66, &p2[9].f38, &sp10);

        p2 = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) * 8) + 0xC18) | 0x06000000, arg0->f66, &p2[3].f38, &sp10);
    }
}
