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
    u8 pad[27];
} S6d718Elem;

typedef struct {
    S6d718Elem arr[30];
    u8 pad[2];
    u8 cnt;
} S6d718;

extern void func_8004fc34(s32, S6d718Elem *);
extern void func_8004fc3c(s32, S6d718Elem *);
extern S6d718 D_8010bc34;

void func_8006d718(void) {
    u32 i;
    S6d718Elem *p;
    u32 cnt = D_8010bc34.cnt;

    if (cnt != 0) {
        i = 0;
        p = D_8010bc34.arr;
        do {
            if (p->f0 & 0x80) {
                func_8004fc34(i, p);
            } else if (p->f0 & 0x40) {
                func_8004fc3c(i, p);
            }
            p++;
            i++;
        } while (i < cnt);
    }
}
