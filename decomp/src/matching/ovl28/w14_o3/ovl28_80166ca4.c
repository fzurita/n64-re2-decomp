typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Work28;

extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);

void ovl28_80166ca4(Work28 *arg0) {
    SVECTOR sv;
    u8 *p;
    u8 *q;

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0xFE28 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x328, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x328, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x38, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x1B0, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x1350, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0xA80, &sv);

    p = arg0->f234;
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    func_80037780((((func_80033604() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x618, &sv);

    q = arg0->f234;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x1B0, (SVECTOR *)0);

    q = arg0->f234;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0xEE8, (SVECTOR *)0);

    q = arg0->f234;
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x618, (SVECTOR *)0);
}
