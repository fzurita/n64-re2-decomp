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
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u16 h6;
} Arg1;

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
} Entry14;

extern s32 func_80033604();
extern s32 func_80037780();
extern s32 ovl14_80162d04();
extern s32 ovl14_80162f08();
extern Entry14 ovl14_D_80168a50[];
s32 ovl14_80162ba4(void *arg0, Arg1 *arg1, s32 arg2) {
    u8 *temp_s4;
    s32 var_s0;
    s32 var_s2;
    s32 temp_s5;
    Entry14 *temp_a3;

    var_s0 = arg1->b0;
    temp_s4 = *(u8 **)((s8 *)(arg0) + (0x234));
    temp_s5 = arg1->b3;
    if (arg2 != 0) {
        var_s2 = arg1->b2;
    } else {
        var_s2 = arg1->b1;
    }
    if (var_s0 != 0) {
        do {
            u8 idx;
            var_s0 -= 1;
            idx = func_80033604() & (temp_s5 - 1);
            temp_a3 = &ovl14_D_80168a50[var_s2 + idx];
            func_80037780((arg1->b4 << 0x18) | (arg1->b5 << 0x10) | arg1->h6, 0, temp_s4 + (temp_a3->h6 * 0x178) + 0x38, temp_a3);
        } while (var_s0 != 0);
    }
    (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0;
    switch (*(u8 *)((s8 *)(arg0) + (0x2CB))) {
    case 1:
        break;
    case 11:
        if (temp_s4[0x63] == 0x48) {
            break;
        }
        ovl14_80162f08(arg0, 0x16, 0x58, 0x58, 0x58);
        break;
    case 14:
        ovl14_80162d04(arg0);
        ovl14_80162f08(arg0, 0x16, 0x48, 0x48, 0x48);
        break;
    case 10:
    case 16:
    case 17:
    case 19:
        ovl14_80162f08(arg0, 0x16, 0x48, 0x48, 0x48);
        break;
    }
}
