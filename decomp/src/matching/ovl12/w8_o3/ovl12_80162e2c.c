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
    u8 pad0[0x19A78];
    u16 f_19A78;
} GlobalC76B0;

extern void func_80032b5c();
extern void func_80077d18();
extern s32 func_80089d54();
extern void ovl12_80162f54();
extern GlobalC76B0 D_800c76b0;

void ovl12_80162e2c(void *arg0, s32 arg1, s32 arg2) {
    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        ovl12_80162f54(arg0, 0x41, -0x118);
        *(u8 *)((u8 *)arg0 + 0x25C) |= 2;
        if (*(u8 *)((u8 *)arg0 + 0x1E8) == 12) {
            *(u16 *)((u8 *)arg0 + 0x66) -= 0x20;
        } else if (*(u8 *)((u8 *)arg0 + 0x1E8) == 13) {
            *(u16 *)((u8 *)arg0 + 0x66) += 0x20;
        }
    }
    func_80032b5c(arg0, 0);
    func_80089d54(arg0, arg1, arg2, 0x200);
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
        *(s16 *)((u8 *)arg0 + 6) = 0x100;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x118;
        *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
        *(s8 *)((u8 *)arg0 + 0x2BE) = 1;
        *(s32 *)arg0 = (*(s32 *)arg0 | 0x10000000) & 0xFBFFFFFF;
        func_80077d18(3, arg0);
        D_800c76b0.f_19A78 |= 0x20;
    }
}
