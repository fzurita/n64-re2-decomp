#include "common.h"

typedef struct {
    s16 x, y, z;
} SVec;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} EnemyWork;

extern u32 func_80033604(void);
extern void func_80037780(s32, s16, u8 *, SVec *);

void ovl20_8016524c(EnemyWork *arg0, u8 arg1) {
    SVec sv;
    u8 *p3;

    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = (s16)(0xFC98 - (func_80033604() & 0xFF));
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, p + 0x38, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, p + 0x38, &sv);
    }
    p3 = arg0->f234;
    sv.x = 0x80 - (func_80033604() & 0xFF);
    sv.y = (s16)(0xFC98 - (func_80033604() & 0xFF));
    sv.z = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, p3 + 0x1B0, &sv);
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x1B0, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, p + 0xD70, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, p + 0x790, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (func_80033604() & 0xFF);
        sv.y = 0x80 - (func_80033604() & 0xFF);
        sv.z = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, p + 0x4A0, &sv);
    }

    if (arg1) {
        {
            u8 *p = arg0->f234;
            func_80037780((((func_80033604() & 0xFF) << 2) + 0x17D0) | 0x040F0000, arg0->f66, p + 0x328, NULL);
        }
        p3 = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) << 2) + 0x1FA0) | 0x040F0000, arg0->f66, p3 + 0x38, NULL);
    }
}
