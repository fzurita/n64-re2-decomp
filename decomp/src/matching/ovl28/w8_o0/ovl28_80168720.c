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

typedef struct { u8 b[5]; } S5;
typedef struct { u8 b[3]; } S3;
typedef struct { u8 b[6]; } S6;

extern S5 ovl28_D_80168e84;
extern S3 ovl28_D_80168e8c;
extern S6 ovl28_D_80168e90;
void ovl28_80168720(void *arg0, s32 arg1, s32 arg2) {
    S5 sp0 = ovl28_D_80168e84;
    S3 sp8 = ovl28_D_80168e8c;
    S6 sp10 = ovl28_D_80168e90;
    u8 temp_a2;
    u8 temp_v1;
    u8 *var_v0;

    var_v0 = (u8 *)(((*(u8 *)((s8 *)(arg0) + (0x2C1))) * 2) + arg2);
    temp_a2 = var_v0[0];
    if (temp_a2 != 0xFF) {
        temp_v1 = var_v0[1];
        if (temp_v1 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2C0))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
            return;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2C0))) -= 1;
            return;
        }
        (*(u8 *)((s8 *)(arg0) + (0x2C0))) = temp_v1;
        (*(u8 *)((s8 *)(arg0) + (0x2C2))) = temp_a2;
        (*(u8 *)((s8 *)(arg0) + (0x2C1))) += 1;
    }
}
