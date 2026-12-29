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
    u8 pad[0x1C];
    u8 *f1c;
} S72978Arg;

typedef struct {
    u8 pad[0x1AA];
    u16 f1aa;
} S72978E1130;

typedef struct {
    u8 pad[8];
    u8 f8;
    u8 f9;
    u8 fa;
} S72978BF98;

extern void func_80026a88(void);
extern void func_8005a3d0(S72978E1130 *);
extern void func_8005aaf8(S72978E1130 *);
extern s32 func_8008c51c(s32);
extern S72978E1130 D_800e1130;
extern S72978BF98 D_8012bf98;

s32 func_80072978(S72978Arg *arg0) {
    s32 val;
    S72978E1130 *p = &D_800e1130;

    val = arg0->f1c[1];
    p->f1aa = (p->f1aa & 0xF000) | val;
    if (val != 0) {
        D_8012bf98.f8 = func_8008c51c(val);
        D_8012bf98.fa = val;
    } else {
        D_8012bf98.f8 = 0x80;
        D_8012bf98.fa = 0;
    }
    func_8005aaf8(p);
    func_8005a3d0(p);
    func_80026a88();
    arg0->f1c += 2;
    return 1;
}
