typedef unsigned char u8;
typedef signed char s8;
typedef int s32;

typedef struct {
    s32 f[10];
} Light72670;

typedef struct {
    u8 pad0[0x1C];
    s8 *f1C;
} Arg72670;

extern void func_8006cdf0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern Light72670 D_800c4f80[];
extern s32 D_800e9250;

s32 func_80072670(Arg72670 *arg0) {
    Light72670 *base = D_800c4f80;
    Light72670 *l = &base[D_800e9250];
    s8 *p = arg0->f1C;
    s32 dx = p[1];
    s32 dy = p[2];

    func_8006cdf0(l->f[0], l->f[1], l->f[2], l->f[3], l->f[4], l->f[5],
                  l->f[6] - dx, l->f[7] - dx, l->f[8] - dy, l->f[9] - dy, 0, 0);
    arg0->f1C += 3;
    return 1;
}
