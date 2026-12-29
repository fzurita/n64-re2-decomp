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
    u32 d[20];
} S6bebc80;

extern void func_8000e980(void *);
extern void func_8000ec60(s32);
extern void func_8006be10(void);
extern s32 D_801127b8;
extern S6bebc80 D_80112978;
extern S6bebc80 D_801129c8;

void func_8006bebc(s32 arg0) {
    D_80112978 = D_801129c8;
    func_8000e980(&D_80112978);
    func_8006be10();
    if (D_801127b8 != 0) {
        func_8000ec60(arg0);
    }
}
