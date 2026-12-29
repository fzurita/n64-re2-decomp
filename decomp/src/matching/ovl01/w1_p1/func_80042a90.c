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
    u8 pad[0xA0];
    s16 a0;
    s16 a2;
    s16 a4;
    s16 a6;
    s16 a8;
    s16 aa;
    s16 ac;
    s16 ae;
} S_80131550;
extern u16 D_801137da;
extern u16 D_801137de;
extern S_80131550 D_80131550;
void func_80042a90(void) {
    S_80131550 *p = &D_80131550;
    s16 temp_v1;
    s16 temp_a0;

    p->a4 = 0x1FF;
    p->ac = 0x1FF;
    p->a6 = 0;
    p->ae = 0;
    temp_v1 = D_801137da * 2;
    temp_a0 = D_801137de * 2;
    p->a0 = temp_v1;
    p->a2 = temp_a0;
    p->a8 = temp_v1;
    p->aa = temp_a0;
}
