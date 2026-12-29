#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Work;

extern s32 func_80033604(void);
extern void func_80037780(u32, s16, void *, SVECTOR *);

void ovl32_80163e98(Work *arg0) {
    SVECTOR sp10;
    u8 *p1;
    u8 *p2;

    p1 = arg0->f234;
    sp10.vx = 0x1091 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0x934 - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0x100 - (func_80033604() & 0xFF) * 2;
    p1 += 0x38;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, p1, &sp10);

    sp10.vx = 0x1091 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0xEAC - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0x510 - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);

    sp10.vx = 0xD71 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0xB28 - (func_80033604() & 0xFF) * 2;
    sp10.vz = -0x450 - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, p1, &sp10);

    sp10.vx = 0x6CD - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0xC4 - (func_80033604() & 0xFF) * 2;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);

    p2 = arg0->f234;
    sp10.vx = 0x6B8 - (func_80033604() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (func_80033604() & 0xFF) * 2;
    sp10.vz = 0xC4 - (func_80033604() & 0xFF) * 2;
    p2 += 0x1B0;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1A28) | 0x06000000, arg0->f66, p2, &sp10);
    func_80037780((((func_80033604() & 0xFF) * 4) + 0xFA0) | 0x040F0000, arg0->f66, p2, &sp10);
}
