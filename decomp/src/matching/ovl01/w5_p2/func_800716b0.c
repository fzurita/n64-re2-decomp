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
    u8 pad0[0x1C];
    u8 *f1c;
} S716b0Arg;

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad0[0x18 - 2];
    s16 f18;
    u8 pad1[0x6C - 0x1A];
    s32 f6c;
    u8 pad2[0x7C - 0x70];
} S716b0Ent;

extern void func_80038ff0(void);
extern s32 func_800717a0(s8, s8);
extern S716b0Ent D_800ebda8[96];

s32 func_800716b0(S716b0Arg *arg0) {
    u8 *cmd = arg0->f1c;
    u8 type = cmd[1];

    if (type != 6) {
        s32 id = func_800717a0((s8)type, (s8)cmd[2]);
        u32 i;
        for (i = 0; i < 96; i++) {
            if (D_800ebda8[i].f6c == id) {
                D_800ebda8[i].f01 = 0;
                D_800ebda8[i].f00 = 0;
                D_800ebda8[i].f18 = 0;
            }
        }
    } else {
        func_80038ff0();
    }
    arg0->f1c += 3;
    return 1;
}
