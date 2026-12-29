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
    volatile u16 f0;
    u8 pad[0x1C6];
} Unk4ce14;
extern Unk4ce14 D_8010b328[];
void func_8004ce14(s32 arg0) {
    D_8010b328[arg0].f0 = 0;
}
