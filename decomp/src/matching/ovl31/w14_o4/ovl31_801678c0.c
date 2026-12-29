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
    u8 pad00[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);

void ovl31_801678c0(Work *arg0) {
    SVECTOR pos;
    u8 *p;
    u8 *q;

    p = arg0->f234;
    pos.vx = 0x80 - (func_80033604() & 0xFF);
    pos.vy = 0xFE28 - (func_80033604() & 0xFF);
    pos.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x2668, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (func_80033604() & 0xFF);
    pos.vy = 0x80 - (func_80033604() & 0xFF);
    pos.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x2668, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (func_80033604() & 0xFF);
    pos.vy = 0x80 - (func_80033604() & 0xFF);
    pos.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x38, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (func_80033604() & 0xFF);
    pos.vy = 0x80 - (func_80033604() & 0xFF);
    pos.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x1B0, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (func_80033604() & 0xFF);
    pos.vy = 0x80 - (func_80033604() & 0xFF);
    pos.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x11D8, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (func_80033604() & 0xFF);
    pos.vy = 0x80 - (func_80033604() & 0xFF);
    pos.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x1350, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (func_80033604() & 0xFF);
    pos.vy = 0x80 - (func_80033604() & 0xFF);
    pos.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0xEE8, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (func_80033604() & 0xFF);
    pos.vy = 0x80 - (func_80033604() & 0xFF);
    pos.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x618, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (func_80033604() & 0xFF);
    pos.vy = 0x80 - (func_80033604() & 0xFF);
    pos.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x17B8, &pos);

    q = arg0->f234;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x1B0, NULL);
    q = arg0->f234;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x11D8, NULL);
    q = arg0->f234;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x618, NULL);
}
