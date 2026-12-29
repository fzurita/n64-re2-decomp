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
    u8 pad0[0x1C];
    u8 *f1C;
    u8 pad20[0x134];
    void *f154;
    s32 f158[6];
} Arg_6fb48;

typedef struct {
    u8 pad0[0x19D38];
    void *f19D38[16];
} S_800c76b0;

typedef struct {
    u8 pad[0x368];
} Obj_368;

extern S_800c76b0 D_800c76b0;
extern Obj_368 D_800e18f8[];
extern void *D_80132118[];

s32 func_8006fb48(Arg_6fb48 *arg0) {
    s32 *z = arg0->f158;
    u8 *p;
    s32 cmd;
    s32 id;

    z[0] = 0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    z[4] = 0;
    z[5] = 0;

    p = arg0->f1C;
    cmd = p[1];
    id = ((s8 *)p)[2];
    arg0->f1C = p + 3;

    switch (cmd) {
    case 1:
        arg0->f154 = D_800c76b0.f19D38[0];
        break;
    case 2:
        arg0->f154 = D_800c76b0.f19D38[1];
        break;
    case 3:
        arg0->f154 = D_800c76b0.f19D38[id + 2];
        break;
    case 4:
        arg0->f154 = &D_800e18f8[id];
        break;
    case 5:
        arg0->f154 = D_80132118[id];
        break;
    }
    return 1;
}
