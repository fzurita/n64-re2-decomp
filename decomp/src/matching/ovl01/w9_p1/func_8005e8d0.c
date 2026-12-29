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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[0x20];
    s32 f28[3];
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s32 f1E0;
    s16 f1E4;
    s16 f1E6;
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0x2A];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
} WorkObj;

extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_8005c264(WorkObj *);
extern void func_80077adc(s32, void *);
extern s32 func_8008cce4(s32);

void func_8005e8d0(WorkObj *arg0) {
    SVECTOR sv;
    u8 *p;
    u32 flags;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 120;
        sv.vy = 1200;
        sv.vz = 0;
        p += 0x1060;
        func_80037780(0x01002000, 0, p, &sv);
        func_80037780(0x020C1000, arg0->f66, p, &sv);
        func_80037780(0x03081200, 0, p, &sv);
    }
    if (arg0->f1E9 == 8 && func_8008cce4(arg0->f1AA & 0xFFF) == 0) {
        arg0->f6 = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
    }
    {
        s32 target = 10;
        if (arg0->f1E8 == 12) {
            target = 9;
        }
        if (arg0->f1E9 == target) {
            func_8005c264(arg0);
            func_80052bd0(3, 0);
            func_80052c6c(5, 150, 17);
        }
    }
    flags = *arg0->f214;
    if (flags & 0x100000) {
        func_80077adc((flags & 0xF0000) | 0x01000001, arg0->f28);
    }
}
