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
extern s32 func_80032e74();
extern s32 func_800653d0();
extern s32 ovl12_80166528();
extern s32 ovl12_80166590();
extern s32 ovl12_801665e8();
extern void *ovl12_80166bd4();

void ovl12_801628bc(void *arg0) {
    s32 res;
    s32 var_s1;
    u8 *var_s3;
    u8 *p = (u8 *)arg0 + 0x2B4;

    ovl12_80166528(arg0, 0x28, 0xF0);
    var_s1 = 0;
    if (p[5] == 0) {
        var_s3 = ovl12_80166bd4(arg0);
        func_800653d0(arg0, var_s3 + 0x28, 0, 0);
        var_s1 = func_80032e74(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), *(s16 *)(p + 0xC));
        if (p[0x18] >= 0x10 && var_s1 == 0) {
            var_s1 = *(s16 *)(p + 0xC);
        }
        *(u16 *)((u8 *)arg0 + 0x66) += var_s1;
    } else {
        if (--p[5] == 0 || (*(s32 *)((u8 *)arg0 + 0x1AC) & 1)) {
            p[5] = 0;
            p[8] = 0;
        }
    }
    func_80032b5c(arg0, 0);
    ovl12_80166590(arg0, (s16)var_s1);
    res = ovl12_801665e8(arg0);
    if (res != 0) {
        if (res < 0) {
            *(u16 *)(p + 2) += 0xA;
            if (res == -2) {
                *(s8 *)((u8 *)arg0 + 5) = 8;
                *(s16 *)((u8 *)arg0 + 6) = 0;
                return;
            }
            if (res == -4) {
                p[4] = 1;
            }
        } else {
            *(s8 *)((u8 *)arg0 + 5) = 3;
            *(s16 *)((u8 *)arg0 + 6) = 0;
            return;
        }
    }
    if (*(s16 *)(p + 2) >= 0x1C3) {
        if (*(s16 *)(var_s3 + 0x1F2) >= 0x15) {
            *(u16 *)(p + 2) = 0;
        }
        p[4] = 1;
    }
    if (p[4] != 0) {
        p[4] = 0;
        *(s16 *)((u8 *)arg0 + 6) = 0x200;
    }
}
