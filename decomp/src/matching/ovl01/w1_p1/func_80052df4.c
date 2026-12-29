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
    u8 unk0;
    u8 pad[9];
} S_10;

extern S_10 *D_8010bfa0;
extern S_10 *D_8010bfa4;
extern S_10 D_8010bfd8[];
extern S_10 D_8010c124[];
extern u8 D_80112974[2];
void func_80052df4(void) {
    S_10 *var_a0;
    S_10 *var_v1;
    u32 var_a1;

    var_a1 = 0;
    var_a0 = D_8010c124;
    var_v1 = D_8010bfd8;
    do {
        var_v1->unk0 = 0;
        var_a0->unk0 = 0;
        var_a0 += 1;
        var_a1 += 1;
        var_v1 += 1;
    } while (var_a1 < 0x21U);
    D_8010bfa0 = D_8010bfd8;
    D_8010bfa4 = D_8010c124;
    D_80112974[1] = 0;
    D_80112974[0] = 0;
}
