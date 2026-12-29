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

typedef struct S174 {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s8 f4[0x18];
    u8 *f1C;
    u8 pad20[0x120];
    u8 **f140;
    u8 pad144[0x30];
} S174;

extern void func_8006d100(u8);
extern void func_8006d334(void);
extern void func_8006d384(void);
extern s32 (*D_80113898[])(S174 *);
extern S174 D_80113ad0[10];

void func_8006da14(void) {
    u32 i;

    for (i = 0; i < 10U; i++) {
        S174 *p = &D_80113ad0[i];
        if (p->f1 == 0) {
            continue;
        }
    loop:
        func_8006d100(*p->f1C);
        switch (D_80113898[*p->f1C](p)) {
        case 1:
            goto loop;
        case 2:
            continue;
        }
        if (p->f4[p->f2] < 0) {
            continue;
        }
        p->f140--;
        p->f1C = *p->f140;
        p->f4[p->f2]--;
        goto loop;
    }
    func_8006d334();
    func_8006d384();
}
