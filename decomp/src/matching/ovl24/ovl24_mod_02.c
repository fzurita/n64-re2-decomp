/* Merged Pure-C TU: ovl24/ovl24_mod_02 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x1E2];
    s32 f1E8;
    u8 pad1EC[0x84];
    s16 f270;
} Obj_ovl24_80161db0;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x234];
    u8 *f234;
} Obj_ovl24_80161e1c;

extern s32 func_80089d54(void *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);

void ovl24_80161db0(Obj_ovl24_80161db0 *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f5) {
    case 0:
        if (arg0->f270 == 0) {
            break;
        }
        arg0->f5 = 1;
        arg0->f1E8 = 0;
    case 1:
        arg0->f5 += func_80089d54(arg0, arg1, arg2, 0x1000);
        break;
    case 2:
        break;
    }
}

void ovl24_80161e1c(Obj_ovl24_80161e1c *arg0) {
    SVECTOR vec;
    u8 *base = arg0->f234;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    func_80037780(0x05011600, 0, base + 0x38, &vec);
    vec.y = 500;
    vec.x = 0;
    vec.z = 0;
    vec.x = 0;
    vec.y = 200;
    vec.z = 0;
    func_80037780(0x05011600, 0, base + 0x1B0, &vec);
    vec.x = 0;
    vec.y = 0;
    vec.z = -100;
    func_80037780(0x05011200, 0, base + 0x328, &vec);
}
