#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    s16 f0E;
    s16 f10;
} PartSub;

typedef struct {
    u8 pad00[0x120];
    PartSub *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part; /* size 0x178 */

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x1E1];
    u32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x1D];
    s16 f27A;
} EnemyWork;

extern void func_80066288(EnemyWork *, Part *);
extern void func_80066554(EnemyWork *, Part *);
extern void func_80089d54(EnemyWork *, s32, s32, s32);

void ovl28_801627d4(EnemyWork *arg0, s32 arg1, s32 arg2) {
    Part *p;
    s32 i;

    switch (arg0->f06) {
        case 0:
            arg0->f1E8 = 0x1F00;
            arg0->f06 = 1;
            arg0->f207 = 1;
            arg0->f206 = 1;
            arg0->f25C &= 0xFD;
        case 1:
            func_80089d54(arg0, arg1, arg2, 0x80);
            p = arg0->f234;
            i = 16;
            do {
                i--;
                p->f124 += arg0->f207 * 35;
                p->f126 += arg0->f207 * 35;
                p->f128 += arg0->f207 * 35;
                p++;
            } while (i != 0);
            arg0->f27A += arg0->f207 * 16;

            p = &arg0->f234[1];
            p->f120->f0C -= arg0->f207 * 200;
            func_80066288(arg0, p);

            p = &arg0->f234[2];
            p->f120->f0C -= arg0->f207 * 200;
            func_80066288(arg0, p);

            p = &arg0->f234[5];
            p->f120->f0C -= arg0->f207 * 200;
            func_80066288(arg0, p);

            p = &arg0->f234[4];
            p->f120->f0C -= arg0->f207 * 200;
            p->f120->f10 += arg0->f207 * 200;
            if (p->f120->f0C < 0) {
                arg0->f207 *= -1;
            }
            if (p->f120->f0C > 0x1000) {
                arg0->f207 *= -1;
            }
            func_80066288(arg0, p);
            func_80066554(arg0, p);

            p = &arg0->f234[1];
            p->f120->f0C -= arg0->f207 * 200;
            func_80066288(arg0, p);
            break;
    }
}
