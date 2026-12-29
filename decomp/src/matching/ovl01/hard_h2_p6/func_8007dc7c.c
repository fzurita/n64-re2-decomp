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

typedef struct S7dc7c S7dc7c;
struct S7dc7c {
    u8 pad0[6];
    s16 f06;
    u8 pad1[0x1AA - 8];
    u16 f1aa;
    u8 pad2[0x1F0 - 0x1AC];
    u16 f1f0;
    s16 f1f2;
    u8 pad3[0x207 - 0x1F4];
    s8 f207;
    u8 pad4[0x250 - 0x208];
    S7dc7c *f250;
    u8 pad5[0x26F - 0x254];
    u8 f26f;
};

void func_8007dc7c(S7dc7c *arg0) {
    S7dc7c *p = arg0->f250;

    if (p->f26f == 0 && p->f1f2 >= 0) {
        if (!(p->f1aa & 0x2000)) {
            if (--arg0->f207 >= 0) {
                arg0->f06 = 0x200;
            } else {
                arg0->f06 = 0x200;
                arg0->f207 = 13;
            }
            return;
        }
        if ((arg0->f1aa & 1) && (arg0->f1f0 & 0x2000)) {
            if (--arg0->f207 >= 0) {
                arg0->f06 = 0x200;
            } else {
                arg0->f06 = 0x200;
                arg0->f207 = 13;
            }
            return;
        }
        if (p->f1f2 < 0 || (p->f1aa & 0x2000)) {
            arg0->f06 = 0x300;
        }
    } else {
        arg0->f06 = 0x300;
    }
}
