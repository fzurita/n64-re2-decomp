typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0xC];
    s16 fC;
    u8 padE[0xA];
    s16 f18;
} Sub120;

typedef struct {
    u8 pad0[0x120];
    Sub120 *f120;
} Work2;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7D];
    u8 f2B5;
    u8 pad2B6[1];
    s8 f2B7;
    s16 f2B8;
    s16 f2BA;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);

void ovl32_80166500(Work *arg0, Work2 *arg1) {
    SVECTOR sv;
    s32 s4;
    u32 r1;
    u32 r2;
    u8 *p;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = 0;
        arg0->f2BA = 0;
        arg0->f2B7 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->fC -= arg0->f2B8;
        if (arg1->f120->fC < -0xFD0) {
            arg0->f2B5 = 2;
        }
        arg0->f2B8 += 0x20;
        break;
    case 2:
        arg1->f120->fC += 0x20 + ((s32)((func_80033604() & 0xFF) << 2) * (1 - ((arg0->f2BA & 1) << 1)));
        if (arg1->f120->fC > 0x1F40) {
            arg1->f120->fC = 0x1F40;
        }
        if (arg1->f120->fC < -0x1388) {
            arg1->f120->fC = -0x1388;
        }
        if (++arg0->f2BA > 300) {
            arg0->f2B5 = 3;
        }
        s4 = 0x1FA0;
        if (arg0->f2BA > 150) {
            s4 = 0x17D0;
        }
        if (arg0->f2BA > 250) {
            s4 = 0xFD0;
        }
        if (arg0->f2BA & 1) {
            p = arg0->f234;
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            r1 = func_80033604();
            r2 = func_80033604();
            func_80037780((((r1 & 1) + (r2 & 0x10)) << 16) | (s4 + ((func_80033604() & 0xFF) << 2)), arg0->f66, p + 0x618, &sv);
        }
        break;
    case 3:
        arg1->f120->fC += 0x40;
        if (arg1->f120->fC > 12000) {
            arg0->f2B5 = 4;
        }
        break;
    case 4:
        arg1->f120->fC -= 0x80;
        if (arg1->f120->fC < 0) {
            arg0->f2B5 = 5;
        }
        break;
    case 5:
        break;
    }
}
