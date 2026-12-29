#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part;

typedef struct Work {
    u8 pad0[0x234];
    Part *f234;
    u8 pad238[0x95];
    u8 f2CD;
    u8 pad2CE[0x2];
    void (*f2D0)(struct Work *);
} Work;

extern s32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);

void ovl15_80165814(Work *arg0) {
    SVECTOR sp10;
    Part *parts = arg0->f234;

    switch (arg0->f2CD) {
    case 0:
        arg0->f2D0 = ovl15_80165814;
        arg0->f2CD++;
        return;
    case 1:
        sp10.vx = ((s8)func_80033604()) * 2 + 0x12C;
        sp10.vy = ((s8)func_80033604()) * 2;
        sp10.vz = ((s8)func_80033604()) * 4 + 0xC8;
        func_80037780(0x26032000, 0, &parts[6].f38, &sp10);
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        sp10.vx = ((s8)func_80033604()) * 4 + 0x12C;
        sp10.vy = ((s8)func_80033604()) * 2;
        sp10.vz = ((s8)func_80033604()) * 2 + 0xC8;
        func_80037780(0x64000, ((s8)func_80033604()) * 16, &parts[7].f38, &sp10);
        sp10.vx = ((s8)func_80033604()) * 4 + 0x12C;
        sp10.vy = ((s8)func_80033604()) * 2;
        sp10.vz = ((s8)func_80033604()) * 2 + 0xC8;
        func_80037780(0x34000, ((s8)func_80033604()) * 16, &parts[7].f38, &sp10);
        sp10.vx = ((s8)func_80033604()) * 2 + 0x12C;
        sp10.vy = ((s8)func_80033604()) * 2;
        sp10.vz = ((s8)func_80033604()) * 4 + 0xC8;
        func_80037780(0x08024000, ((s8)func_80033604()) * 16, &parts[6].f38, &sp10);
        func_80037780(0x08024000, ((s8)func_80033604()) * 16, &parts[6].f38, &sp10);
        break;
    }
    if (arg0->f2CD == 0x40) {
        arg0->f2D0 = NULL;
    }
    arg0->f2CD++;
}
