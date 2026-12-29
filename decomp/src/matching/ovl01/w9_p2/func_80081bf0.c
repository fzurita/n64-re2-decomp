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

extern s32 func_80089d54(void *, s32, s32, s32);

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    u16 f66;
    u8 pad68[0x182];
    s8 f1EA;
    u8 pad1EB[0x7D];
    u16 f268;
    u8 pad26A[6];
    u16 f270;
    u16 f272;
} Arg_81bf0;

void func_80081bf0(Arg_81bf0 *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1EA = 7;
        if (arg0->f268 & 0x40) {
            arg0->f1EA = 0;
        }
    case 1:
        if (func_80089d54(arg0, arg1, arg2, ((((u8 *)arg0)[0x269] >> 7) << 16) | 0x200) != 0) {
            arg0->f6 = 2;
            if (arg0->f268 & 4) {
                arg0->f6 = 1;
            }
            arg0->f66 += arg0->f272;
        } else {
            u16 flg = arg0->f268;
            if (flg & 8) {
                u32 m = flg & 0x80;
                s32 b = (m != 0);
                if (func_80089d54(arg0, arg1, arg2, (b << 16) | 0x200) != 0) {
                    arg0->f6 = 2;
                    if (arg0->f268 & 4) {
                        arg0->f6 = 1;
                    }
                    arg0->f66 += arg0->f272;
                }
            }
            arg0->f66 += arg0->f270;
        }
        break;
    case 2:
        break;
    }
}
