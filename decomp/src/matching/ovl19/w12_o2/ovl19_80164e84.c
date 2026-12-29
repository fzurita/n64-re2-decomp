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
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x58];
    u32 f60;
    u8 pad64[0x114];
} Part;

typedef struct {
    u8 pad00[0xE];
    u8 f0E;
    u8 pad0F[9];
    u32 f18;
} Sub208;

typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0x1E2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x12];
    Sub208 *f208;
    u8 pad20C[0x28];
    Part *f234;
} Work;

extern void func_8003247c(Work *);
extern void func_8004a5b4(u32 *, s32);
extern void func_80089d54(Work *, s32, s32, s32);

void ovl19_80164e84(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    Sub208 *sub = arg0->f208;
    Part *p;
    s32 i;

    switch (arg0->f05) {
    case 0:
        arg0->f1F2 = -1;
        arg0->f05 = 1;
        arg0->f1E8 = 0x09000000;
        arg0->f1F4 = 0;
        func_80089d54(arg0, arg1, arg2, 0x100);
    case 1:
        if (++arg0->f1F4 == 0x1F) {
            i = 10;
            p = arg0->f234;
            do {
                func_8004a5b4(&p->f04, 1);
                p->f04 |= 2;
                p->f60 -= 0x103010;
                p++;
                i--;
            } while (i != 0);
        }
        if (arg0->f1F4 >= 0x1F) {
            p = arg0->f234;
            i = 10;
            if ((u8)p->f60 != 0) {
                do {
                    p->f60 -= 0x10001;
                    p++;
                    i--;
                } while (i != 0);
            }
            p = arg0->f234;
            i = 10;
            if (p->f60 & 0xFF00) {
                do {
                    p->f60 -= 0x100;
                    p++;
                    i--;
                } while (i != 0);
            }
        }
        p = arg0->f234;
        if ((p->f60 & 0xFFFFFF) == 0) {
            arg0->f05 = 2;
        }
        if (sub->f18 & 0xFF0000) {
            sub->f18 -= 0x10000;
        }
        if (sub->f18 & 0xFF000000) {
            sub->f18 -= 0x02000200;
        }
        ((u8 *)&sub->f18)[3] = 1;
        break;
    case 2:
        func_8003247c(arg0);
        sub->f0E = 0;
        break;
    }
}
