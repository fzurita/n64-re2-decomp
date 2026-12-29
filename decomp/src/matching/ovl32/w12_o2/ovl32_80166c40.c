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
    u8 pad00[0x38];
    u8 f38[0x140];
} Part;

typedef struct {
    u8 pad00[0x66];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x4A];
    Part *f234;
    u8 pad238[0x8A];
    u16 f2C2;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);

void ovl32_80166c40(Work *arg0) {
    SVECTOR sv;
    Part *p;

    if (!(arg0->f2C2 & 4)) {
        return;
    }
    if (!(arg0->f2C2 & 2)) {
        return;
    }
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    if ((arg0->f1E9 & 7) == 0) {
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[0].f38, &sv);
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[4].f38, &sv);
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[5].f38, &sv);
    }
    if ((arg0->f1E9 & 7) == 4) {
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[6].f38, &sv);
        p = arg0->f234;
        sv.vx += 0x4B0;
        sv.vy += 0x190;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[1].f38, &sv);
    }
}
