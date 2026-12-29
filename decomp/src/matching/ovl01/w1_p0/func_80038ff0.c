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
    u8 f0;
    u8 f1;
    u8 pad2[0x16];
    s16 f18;
    u8 pad1A[0x62];
} Unk38ff0;

extern Unk38ff0 D_800eebac[];
void func_80038ff0(void) {
    Unk38ff0 *p;
    Unk38ff0 *end = D_800eebac;

    p = end - 96;
    do {
        p++;
        p->f1 = 0;
        p->f0 = 0;
        p->f18 = 0;
    } while (p != end);
}
