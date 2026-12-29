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
    u16 f19A78;
    u16 f19A7A;
    u8 pad1[0x19C22 - 0x19A7C];
    u8 f19C22;
} S_800c76b0;

extern s32 ovl12_801621a0();
extern void ovl12_80166ba0();
extern S_800c76b0 D_800c76b0;
void ovl12_801623cc(void *arg0) {
    s32 temp_a1;

    temp_a1 = ovl12_801621a0();
    if (D_800c76b0.f19C22 == (*(u8 *)((s8 *)(arg0) + (0x1A2)))) {
        if ((*(u32 *)((s8 *)(arg0) + (0x28C)) < 0xFA0U) || (temp_a1 == 1) || (D_800c76b0.f19A78 & 0x20)) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        } else if (D_800c76b0.f19A7A & 1) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 2;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
    }
    ovl12_80166ba0(arg0, temp_a1);
}
