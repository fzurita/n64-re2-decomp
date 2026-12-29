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
    u8 pad[0x19A3C];
    s32 f19a3c;
} S804d4G;

extern void func_80033680(void *, s32, s32);
extern void func_80077d18(s32, void *);
extern u8 func_80089d54(void *, s32, s32, s32);
extern S804d4G D_800c76b0;

void func_800804d4(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x02000700;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        func_80077d18(3, arg0);
        D_800c76b0.f19a3c |= 0x04000000;
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
        break;
    }
    if (*(u8 *)((s8 *)arg0 + 0x1EA) == 0) {
        func_80033680(arg0, 0, 1);
    }
}
