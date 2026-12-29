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

extern s32 func_80001180();
extern s32 func_8004cbf4();
extern s32 func_8004ce40();
typedef struct {
    u8 f0;
    s32 f4;
} Unk4cd08;

extern Unk4cd08 D_8010b2e0[];
void func_8004cd08(s32 arg0) {
    func_8004cbf4(func_80001180(D_8010b2e0[arg0].f0));
    func_8004ce40(D_8010b2e0[arg0].f4);
}
