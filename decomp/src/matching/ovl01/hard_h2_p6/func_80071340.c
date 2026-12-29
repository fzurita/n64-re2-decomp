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
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8[3];
    s16 fe;
} Cmd71340;

typedef struct {
    u8 pad[0x1C];
    Cmd71340 *f1c;
} Arg71340;

extern void func_80037780(u32, s32, s32, u16 *);
extern s32 func_800717a0(s32, s32);

s32 func_80071340(Arg71340 *arg0) {
    u16 sp10[3];
    u32 f2;
    Cmd71340 *p = arg0->f1c;
    u32 f4 = p->f4;
    s32 tmp;
    u32 a0;

    f2 = p->f2;
    tmp = func_800717a0((s32)(f4 << 16) >> 24, (s8)f4);
    f4 = p->f6;
    a0 = ((f2 >> 8) << 24) | ((f2 & 0xFF) << 16) | f4;
    sp10[0] = p->f8[0];
    sp10[1] = p->f8[1];
    sp10[2] = p->f8[2];
    func_80037780(a0, p->fe, tmp, sp10);
    arg0->f1c = p + 1;
    return 1;
}
