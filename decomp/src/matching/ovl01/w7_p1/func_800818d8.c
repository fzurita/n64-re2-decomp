typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct {
    s16 a[3];
} Arr818d8;

typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 pad7[0x1E1];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} Arg818d8;

extern u8 func_80081f4c(Arg818d8 *, s32, s32);
extern void func_80083758(void *, u8);
extern Arr818d8 D_800b9cf0;
extern s32 D_800e8d00;

void func_800818d8(Arg818d8 *arg0) {
    Arr818d8 tbl = D_800b9cf0;

    switch (arg0->f6) {
    case 0: {
        s32 v = tbl.a[0];
        arg0->f6 = 1;
        arg0->f1E8 = (v << 24) + 0x700;
    }
    case 1:
        if (func_80081f4c(arg0, arg0->f21C, arg0->f220) != 0) {
            func_80083758(&D_800e8d00, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 0x15;
                arg0->f6 = 2;
            }
        }
        break;
    }
}
