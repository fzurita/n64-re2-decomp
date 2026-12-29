#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part29;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part29 *f234;
} Work29;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);

void ovl29_8016780c(Work29 *arg0) {
    SVECTOR vec;

    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0xFE28 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, &p[2].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, &p[2].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, &p[0].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, &p[1].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[12].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[13].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[10].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[4].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[16].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) << 2) + 0x1000) | 0x040F0000, arg0->f66, &p[1].f38, NULL);
    }
    {
        Part29 *p = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) << 2) + 0x1000) | 0x040F0000, arg0->f66, &p[12].f38, NULL);
    }
    {
        Part29 *p = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) << 2) + 0x1000) | 0x040F0000, arg0->f66, &p[4].f38, NULL);
    }
}
