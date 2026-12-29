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
    u16 f00;
    u16 f02;
    u16 f04;
} S72ddcTri;

typedef struct {
    u8 pad[0x10];
    S72ddcTri tris[4];
} S72ddcEntry;

typedef struct {
    u8 pad[0x2C];
    S72ddcEntry *f2c;
} S72ddcRoom;

typedef struct {
    u8 pad[0x1827C];
    S72ddcRoom *f1827c;
} S72ddcGlob;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u16 f04;
} S72ddcCmd;

typedef struct {
    u8 pad[0x1C];
    S72ddcCmd *f1c;
} S72ddcObj;

extern S72ddcGlob D_800c76b0;

s32 func_80072ddc(S72ddcObj *arg0) {
    S72ddcCmd *cmd = arg0->f1c;
    S72ddcTri *tri = &D_800c76b0.f1827c->f2c[cmd->f01].tris[cmd->f02];

    switch (cmd->f03) {
    case 11:
        tri->f00 = cmd->f04;
        break;
    case 12:
        tri->f02 = cmd->f04;
        break;
    case 13:
        tri->f04 = cmd->f04;
        break;
    }
    arg0->f1c = cmd + 1;
    return 1;
}
