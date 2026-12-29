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
    u16 vx;
    u16 vy;
    u16 vz;
} SVECTOR;

typedef struct {
    u8 pad0[8];
    u8 f8[0x30];
    u8 f38[0x16];
    u16 f4E;
    u8 pad50[6];
    u16 f56;
} Sub5c3e8;

typedef struct {
    u8 pad0[0x14];
    u8 f14[0x52];
    u16 f66;
    u8 pad68[0x140];
    u16 f1A8;
    u8 pad1AA[0x8A];
    Sub5c3e8 *f234;
} Obj5c3e8;

extern u8 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_800424ec(void *, void *, void *);
extern s32 D_800e9028;

static __inline__ s16 sub_ang(u16 a, s32 b) {
    return (s16)(a - b);
}

void func_8005c3e8(Obj5c3e8 *arg0) {
    SVECTOR sv;
    Sub5c3e8 *p = arg0->f234;

    func_800424ec(arg0->f14, p->f8, p->f38);
    sv.vx = p->f4E;
    sv.vy = arg0->f1A8;
    sv.vz = p->f56;
    func_80037780((func_80033604() * 4 + 0x818) | 0x1A000000, sub_ang(arg0->f66, func_80033604() * 4), &D_800e9028, &sv);
    func_80037780((func_80033604() * 4 + 0x818) | 0x1A000000, sub_ang(arg0->f66, func_80033604() * 4 - 0x400), &D_800e9028, &sv);
    func_80037780((func_80033604() * 4 + 0xC00) | 0x1A000000, sub_ang(arg0->f66, func_80033604() * 4 - 0x800), &D_800e9028, &sv);
    func_80037780((func_80033604() * 4 + 0xC00) | 0x1A000000, sub_ang(arg0->f66, func_80033604() * 4 - 0xC00), &D_800e9028, &sv);
}
