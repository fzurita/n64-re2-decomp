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
    u16 a[3];
} S7caec;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad1[0x1E1];
    s32 f1e8;
    u8 pad2[1];
    s8 f1ed;
    u8 pad3[0x2E];
    s32 f21c;
    s32 f220;
} Arg7caec;

extern void func_80089d54(Arg7caec *, s32, s32, s32);
extern S7caec D_800b9c10;

void func_8007caec(Arg7caec *arg0) {
    S7caec sp10 = D_800b9c10;
    u32 v;

    switch (arg0->f06) {
    case 0:
        v = sp10.a[arg0->f1ed];
        arg0->f06 = 1;
        arg0->f1e8 = (v << 24) + 0x700;
    case 1:
        func_80089d54(arg0, arg0->f21c, arg0->f220, 0x200);
        break;
    }
}
