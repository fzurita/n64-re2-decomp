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
    u16 v[3];
} S6_81378;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1E1];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
} Arg81378;

extern void func_80089d54(void *, s32, s32, s32);
extern S6_81378 D_800b9cfc;

void func_80081378(Arg81378 *arg0) {
    S6_81378 sp10 = D_800b9cfc;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = (sp10.v[0] << 24) + 0x700;
        arg0->f6 = 1;
    case 1:
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    }
}
