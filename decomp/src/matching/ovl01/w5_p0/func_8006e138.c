typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad3[5];
    s8 f8[4];
    u8 padC[0x10];
    u8 *f1C;
    u8 *f20[4][4];
} Arg6e138;
extern s32 func_8006e1bc(void *, u8 *, u8);
s32 func_8006e138(Arg6e138 *arg0) {
    u8 *p = arg0->f1C + 2;
    s32 idx;
    arg0->f1C = p;
    idx = arg0->f2;
    if (func_8006e1bc(arg0, p, p[-1]) != 0) {
        arg0->f1C = arg0->f20[idx][arg0->f8[idx]];
        return 1;
    }
    arg0->f8[idx]--;
    return 1;
}
