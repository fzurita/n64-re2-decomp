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

typedef struct { u8 f0, f1, f2, f3, f4, f5; u16 f6; } Arg1;
typedef struct { s16 x, y, z, part; } TblEntry;
extern s32 func_80033604(void);
extern s32 func_80037780();
extern s32 ovl16_80162d04();
extern s32 ovl16_80162f08();
extern TblEntry ovl16_D_80167254[];

s32 ovl16_80162ba4(void *arg0, Arg1 *arg1, s32 arg2) {
    s32 var_s0;
    s32 var_s2;
    s8 *temp_s4;
    s32 temp_s5;
    TblEntry *temp_a3;
    u32 n3;

    var_s0 = arg1->f0;
    temp_s4 = *(s8 **)((s8 *)arg0 + 0x234);
    n3 = arg1->f3;
    if (arg2 != 0) {
        var_s2 = arg1->f2;
    } else {
        var_s2 = arg1->f1;
    }
    if (var_s0 != 0) {
        temp_s5 = n3 - 1;
        do {
            u8 idx;
            var_s0 -= 1;
            idx = func_80033604() & temp_s5;
            temp_a3 = &ovl16_D_80167254[var_s2 + idx];
            func_80037780((arg1->f4 << 0x18) | (arg1->f5 << 0x10) | arg1->f6, 0, temp_s4 + (temp_a3->part * 0x178) + 0x38, temp_a3);
        } while (var_s0 != 0);
    }
    *(s8 *)((s8 *)arg0 + 0x2CF) = 0;
    switch (*(u8 *)((s8 *)arg0 + 0x2CB)) {
    case 1:
        break;
    case 11:
        if (*(u8 *)(temp_s4 + 0x63) != 0x48) {
            ovl16_80162f08(arg0, 0x16, 0x58, 0x58, 0x58);
        }
        break;
    case 14:
        ovl16_80162d04(arg0);
    case 10:
    case 16:
    case 17:
    case 19:
        ovl16_80162f08(arg0, 0x16, 0x48, 0x48, 0x48);
        break;
    }
    if (((u32)arg0 << 1) & 1U) {
        *(s8 *)((s8 *)arg0 + 0x2CF) = *(s8 *)((s8 *)arg0 + 1) + *(s8 *)((s8 *)arg0 + 2) + *(s8 *)((s8 *)arg0 + 3);
    }
}
