/* @rodata_f32 0x47800000=D_800b8a18 */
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
    u32 i[8];
    u32 f[8];
} Mtx32;

void func_80049dd0(f32 *arg0, Mtx32 *arg1, s32 arg2) {
    s32 e1, e2;

    e1 = (s32)(arg0[0] * 65536.0f);
    e2 = (s32)(arg0[1] * 65536.0f);
    arg1->i[0] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
    arg1->f[0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

    e1 = (s32)(arg0[2] * 65536.0f);
    arg1->i[1] = (e1 & 0xFFFF0000);
    arg1->f[1] = ((e1 << 16) & 0xFFFF0000);

    e1 = (s32)(arg0[3] * 65536.0f);
    e2 = (s32)(arg0[4] * 65536.0f);
    arg1->i[2] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
    arg1->f[2] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

    e1 = (s32)(arg0[5] * 65536.0f);
    arg1->i[3] = (e1 & 0xFFFF0000);
    arg1->f[3] = ((e1 << 16) & 0xFFFF0000);

    e1 = (s32)(arg0[6] * 65536.0f);
    e2 = (s32)(arg0[7] * 65536.0f);
    arg1->i[4] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
    arg1->f[4] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

    e1 = (s32)(arg0[8] * 65536.0f);
    arg1->i[5] = (e1 & 0xFFFF0000);
    arg1->f[5] = ((e1 << 16) & 0xFFFF0000);

    if (arg2 != 0) {
        e1 = (s32)(arg0[9] * 65536.0f);
        e2 = (s32)(arg0[10] * 65536.0f);
        arg1->i[6] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
        arg1->f[6] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

        e1 = (s32)(arg0[11] * 65536.0f);
        arg1->i[7] = (e1 & 0xFFFF0000) | 1;
        arg1->f[7] = ((e1 << 16) & 0xFFFF0000);
    }
}
