typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
extern s16 D_80110e7c[][4];
extern s8 D_80110f04[];
typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08;
    u8 pad09[0x23];
    s32 f2C;
    u8 pad30[0x24A];
    s16 f27A;
} Obj5bdf4;
void func_8005bdf4(Obj5bdf4 *arg0, s32 arg1, s16 arg2) {
    s32 v;
    arg0->f00 &= 0x1FFFFFFF;
    v = D_80110e7c[arg2 - 1][D_80110f04[arg0->f08] + 2] + arg0->f2C;
    v *= arg0->f27A;
    v >>= 12;
    if (arg1 < v + D_80110e7c[arg2 - 1][0]) {
        arg0->f00 |= 0x80000000;
    } else if (arg1 > v + D_80110e7c[arg2 - 1][1]) {
        arg0->f00 |= 0x20000000;
    } else {
        arg0->f00 |= 0x40000000;
    }
}