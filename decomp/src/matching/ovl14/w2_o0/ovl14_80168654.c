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
    u8 pad[0x2A];
    s16 unk2A;
    u8 pad2[6];
    s16 unk32;
} Global1130;

extern s32 func_80032d14();
extern Global1130 D_800e1130;
s16 ovl14_80168654(void *arg0) {
    s16 var_v1;
    s16 temp_a0;
    s32 res;
    Global1130 *g = &D_800e1130;

    temp_a0 = (func_80032d14((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), g->unk2A, g->unk32) - (*(u16 *)((s8 *)(arg0) + (0x66)))) & 0xFFF;
    var_v1 = temp_a0;
    if (temp_a0 >= 0x801) {
        var_v1 = temp_a0 | 0xF000;
    }
    do {
        do {
            res = (s32)var_v1 << 16;
        } while (0);
    } while (0);
    return res >> 16;
}
