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

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80089d54();
static inline s32 is_nz(u32 v) { return v != 0; }
void ovl11_801686f0(void *arg0, s32 arg1, s32 arg2) {
    s16 unused[2] = { -450, 250 };
    s32 pad[2];
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((4 - is_nz(*(u16 *)((s8 *)arg0 + 0x26C) & 0x20)) << 0x18) + 0x300;
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0xA;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032b5c(arg0, 0);
        return;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        return;
    }
}
