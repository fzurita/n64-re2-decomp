#include "common.h"

typedef struct {
    u8 b[8];
} Chunk8;

typedef struct {
    s16 x, y, z;
} SVec;

typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    u32 f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x6];
    s16 f276;
};

typedef struct {
    u8 pad0[0x19D38];
    EnemyWork *f19D38[1];
} GState;

extern void func_80032dbc(EnemyWork *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80033680(EnemyWork *, s32, s32);
extern void func_80037780(s32, s32, u8 *, SVec *);
extern u32 func_80089d54(EnemyWork *, s32, s32, s32);
extern GState D_800c76b0;
extern Chunk8 ovl11_D_8016dda4;

void ovl11_8016b820(EnemyWork *arg0, s32 arg1, s32 arg2) {
    Chunk8 tbl = ovl11_D_8016dda4;
    EnemyWork *s1 = D_800c76b0.f19D38[arg0->f276];

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        *((u8 *)arg0 + 6) = 1;
        arg0->f1E8 = ((func_80033604() & 7) << 16) + 0x15000F00;
        arg0->f26F |= 0x80;
    case 1:
        func_80032dbc(arg0, s1->f28, s1->f30, 0x10);
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x10100);
        break;
    case 2:
        *((u8 *)arg0 + 6) = 3;
        arg0->f1E8 = (tbl.b[func_80033604() & 7] << 24) + 0x700;
    case 3:
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        if (*((u8 *)arg0 + 0x1EA) == 0) {
            func_80033680(arg0, 0, 1);
        }
        if (*arg0->f214 & 0x10000) {
            u8 *p = arg0->f234;
            SVec sv;
            sv.x = 0xC8;
            sv.y = 0;
            sv.z = 0;
            func_80037780(0x17B8, (func_80033604() & 0xFF) << 4, p + 0xBF8, &sv);
        }
        break;
    case 4:
        arg0->f1E8 = (tbl.b[func_80033604() & 7] << 24) + 0x30000;
        *((u8 *)arg0 + 6) = 1;
        break;
    }
}
