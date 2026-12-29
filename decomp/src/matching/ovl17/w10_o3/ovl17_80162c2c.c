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
    u8 pad0[7];
    u8 f7;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0x74];
    u32 f28C;
    u32 f290;
    u8 pad294[0x22];
    u16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    u8 pad2BF[0x14];
    u8 f2D3;
} Work;

extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern s16 ovl17_801645e8(void *);
extern void ovl17_801671ec(void *, s32, s32);

s32 ovl17_80162c2c(Work *arg0, s32 arg1, s32 arg2) {
    s32 id;

    switch (arg0->f7) {
    case 0:
        arg0->f7 = 1;
        arg0->f1E8 = 0x0A000300;
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x400);
        if (*arg0->f214 & 0x10000) {
            arg0->f7 = 2;
            func_80077d18(3, arg0);
            if (arg0->f2BE < 2) {
                ovl17_801671ec(arg0, arg0->f2BE + 8, (s16)(arg0->f66 + arg0->f2B6));
            } else {
                if ((arg0->f2D3 != 0) ? ((arg0->f290 & 0x3FFFFFFF) < 3000) : (arg0->f28C < 3000)) {
                    id = 0x89;
                } else {
                    id = 0x88;
                }
                ovl17_801671ec(arg0, id, ovl17_801645e8(arg0));
            }
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f7 = 3;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}
