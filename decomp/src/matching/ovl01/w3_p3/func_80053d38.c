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
    s8 unk0;
    s8 unk1;
    u8 pad2[2];
    s8 unk4[0x168];
    s8 unk16C[0x16B];
    s8 unk2D7;
} S_8010d940;

extern S_8010d940 *D_8010d940;
void func_80053d38(void) {
    S_8010d940 *p;
    s8 *var_a0;
    s8 *var_v1;
    u32 var_a1;

    p = D_8010d940;
    var_a0 = p->unk4;
    var_v1 = p->unk16C;
    for (var_a1 = 0; var_a1 < 0x168U; var_a1++) {
        *var_a0++ = 0x20;
        *var_v1++ = 0;
    }
    p->unk2D7 = 0;
    p->unk1 = 0;
    p->unk0 = 0;
}
