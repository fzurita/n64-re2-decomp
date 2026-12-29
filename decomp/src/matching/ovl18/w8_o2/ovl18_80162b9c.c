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
    u8 pad00[0x4E];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x8A];
    Part *parts;
    u8 pad238[0x26];
    s16 f25E;
} Work;

typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} Entry6;

extern void func_80037780(s32, s32, void *, SVECTOR *);
extern s32 D_800e9028;
extern Entry6 ovl18_D_80162d6c[];

void ovl18_80162b9c(Work *arg0, u8 arg1, s32 arg2) {
    SVECTOR sv;
    Part *p;
    Entry6 *e;
    s32 ang;

    p = arg0->parts;
    p += arg1;
    e = &ovl18_D_80162d6c[arg2 & 0x7F];
    ang = arg0->rot_y + e->c;
    sv.vx = p->f4E;
    sv.vy = p->f52;
    if ((arg2 & 0x80) && arg0->f1A8 < arg0->f25E) {
        sv.vy = arg0->f1A8 + 10;
    }
    sv.vz = p->f56;
    func_80037780((e->a << 24) | (e->b << 16) | e->d, (s16)ang, &D_800e9028, &sv);
}
