typedef unsigned char u8;
typedef int s32;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Arg327ecA;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Arg327ecB;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 pad[16];
} Buf327ec;

extern void func_80004550(Buf327ec *, s32, s32);
extern void func_80004594(Buf327ec *, s32);
extern void func_800045dc(Buf327ec *, s32, s32, s32);
extern void func_800888ec(s32, s32, s32);
extern s32 D_8010b6f8;

s32 func_800327ec(Arg327ecA *arg0, Arg327ecB *arg1) {
    Buf327ec buf;
    s32 f4 = arg0->f4;

    if (f4 != 0) {
        if (f4 != arg0->fC - arg0->f8) {
            s32 ret;
            func_80004550(&buf, D_8010b6f8, f4);
            func_800045dc(&buf, arg0->f0, arg1->f8, arg0->f4);
            ret = buf.f14;
            func_80004594(&buf, 2);
            return ret;
        }
        func_800888ec(arg0->f0, arg0->f8, f4);
    }
    return 0;
}
