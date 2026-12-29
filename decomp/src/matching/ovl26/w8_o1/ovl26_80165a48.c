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
    u8 pad[0x19A78];
    u16 f19A78;
} S_c76b0;

extern s32 ovl26_80165310();
extern s32 ovl26_8016561c();
extern s32 ovl26_801656c0();
extern s32 ovl26_80165d20();
extern S_c76b0 D_800c76b0;

void ovl26_80165a48(void *arg0, s32 arg1, s32 arg2) {
    s8 *temp_s1;

    temp_s1 = (s8 *)arg0 + 0x2B4;
    if (*(u8 *)(temp_s1 + 0x25) == 0) {
        if (*(u8 *)((s8 *)arg0 + 6) == 0) {
            ovl26_80165310(arg0, 3, 6);
            ovl26_80165310(arg0, 3, 6);
            *(s32 *)arg0 &= ~4;
            ovl26_8016561c(arg0, arg1, arg2);
            D_800c76b0.f19A78 &= 0xFFBF;
            *(s8 *)(temp_s1 + 0xD) = 7;
            *(s8 *)(temp_s1 + 0xF) = 3;
            *(s16 *)(temp_s1 + 0x20) = 1;
        } else {
            ovl26_801656c0(arg0, arg1, arg2);
        }
    } else if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = 0x78;
        ovl26_80165310(arg0, 3, 6);
        ovl26_80165310(arg0, 3, 6);
        *(s8 *)(temp_s1 + 0xD) = 7;
        *(s8 *)(temp_s1 + 0xF) = 3;
        *(s16 *)(temp_s1 + 0x20) = 1;
    } else {
        if (--(*(s16 *)((s8 *)arg0 + 0x1F4)) == 0) {
            *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
        }
    }
    ovl26_80165d20(arg0);
}
