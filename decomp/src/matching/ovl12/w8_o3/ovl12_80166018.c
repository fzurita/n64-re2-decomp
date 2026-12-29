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

extern s32 func_80033604();
extern s32 ovl12_80165b38();
extern s32 ovl12_80165dd4();
extern s32 ovl12_80166980();

void ovl12_80166018(void *arg0) {
    s32 idx;
    u32 base;
    u32 off;

    if (*(u8 *)((u8 *)arg0 + 5) == 9 && *(u8 *)((u8 *)arg0 + 0x26E) >= 3) {
        ovl12_80165b38(arg0);
        return;
    }
    *(s8 *)((u8 *)arg0 + 0x2CD) = 1;
    ovl12_80165b38(arg0);
    ovl12_80165dd4(arg0);
    if (*(u8 *)((u8 *)arg0 + 5) == 9) {
        *(s8 *)((u8 *)arg0 + 0x2BB) = 1;
        idx = func_80033604() & 0xF;
        off = idx * 0x178;
        base = *(u32 *)((u8 *)arg0 + 0x234);
        if (!(*(s32 *)(base + off) & 0x4A)) {
            ovl12_80166980(arg0, idx, 7);
        }
    }
    *(s8 *)((u8 *)arg0 + 0x2BB) = 0x12;
}
