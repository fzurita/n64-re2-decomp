typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
} Entry;

extern void func_80004cfc(s32, s32, s32, s32);
extern s32 D_8010b6fc;
extern Entry ovl07_D_80171ce4[];
extern u32 ovl07_D_80172378;
extern s32 ovl07_D_8017237c;

s32 ovl07_801713b0(u32 arg0) {
    u32 i;
    u32 acc;

    acc = 0;
    for (i = 0; i < 9; i++) {
        if (arg0 >= acc && arg0 < acc + ovl07_D_80171ce4[i].f4) {
            if (ovl07_D_80172378 != i) {
                s32 type = ovl07_D_80171ce4[i].f8;
                s32 c2;
                do { c2 = 2; } while (0);
                if (type != c2) {
                    s32 dst = D_8010b6fc;
                    s32 *p;
                    if (type != 0) {
                        dst += 0x17700;
                    }
                    do { p = &ovl07_D_8017237c; } while (0);
                    *p = dst;
                    func_80004cfc(ovl07_D_80171ce4[i].f0, ovl07_D_8017237c, 0, 0);
                    ovl07_D_80172378 = i;
                }
            }
            return ovl07_D_80171ce4[i].f8;
        }
        acc += ovl07_D_80171ce4[i].f4;
    }
    return -1;
}
