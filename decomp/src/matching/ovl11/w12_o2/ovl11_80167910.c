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
    s32 f00;
    u8 pad04[0x34];
    u8 f38[0x28];
    s32 f60;
    u8 pad64[0x114];
} Part;

typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0x60];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part *f234;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);

void ovl11_80167910(Work *arg0) {
    SVECTOR sv;
    Part *p;

    arg0->f1AA |= 0x80;
    sv.vx = 0;
    sv.vy = 0xC8;
    sv.vz = 0;
    p = arg0->f234;
    if (func_80033604() & 1) {
        func_80037780(0x05032710, arg0->f66, p->f38, &sv);
        if (arg0->f234[8].f00 & 1) {
            func_80037780(0x05031388, arg0->f66, arg0->f234[8].f38, NULL);
        }
        if (arg0->f234[3].f00 & 1) {
            func_80037780(0x050313E8, arg0->f66, arg0->f234[3].f38, &sv);
        }
    } else {
        func_80037780(0x05032710, arg0->f66, p->f38, NULL);
        if (arg0->f234[3].f00 & 1) {
            func_80037780(0x05031388, arg0->f66, arg0->f234[3].f38, &sv);
        }
        {
            Part *q = arg0->f234;
            sv.vy = -0xC8;
            if (q[6].f00 & 1) {
                func_80037780(0x050313E8, arg0->f66, q[6].f38, &sv);
            }
        }
    }
    if (arg0->f05 != 0x10) {
        p = arg0->f234;
        p[0].f60 = 0x404040;
        arg0->f234[1].f60 = 0x484848;
        arg0->f234[2].f60 = 0x707070;
        arg0->f234[5].f60 = 0x707070;
        arg0->f234[8].f60 = 0x505050;
        arg0->f234[9].f60 = 0x505050;
        arg0->f234[10].f60 = 0x484848;
        arg0->f234[11].f60 = 0x404040;
        arg0->f234[12].f60 = 0x505050;
        arg0->f234[13].f60 = 0x404040;
        arg0->f234[14].f60 = 0x404040;
    }
}
