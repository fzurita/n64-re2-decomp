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
    u8 pad[0xCD];
    u8 unkCD;
} S_800e9174;

extern void func_8004cd88(s32);
extern void func_8004cdd4(void);
extern S_800e9174 D_800e9174;
extern u8 D_800e9241;
void func_8009acec(void) {
    while (D_800e9174.unkCD == 0) {
        func_8004cd88(1);
    }
    D_800e9241 = 0;
    func_8004cdd4();
}
