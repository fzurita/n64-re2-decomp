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
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0;

extern s32 func_80032e74();
extern s32 func_80033604();
extern s32 func_80089d54();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
void ovl27_80162298(void *arg0, s32 arg1, s32 arg2) {
    s32 *var_s1;
    u16 temp_v0;
    u16 temp_v1;
    void *temp_a0;

    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
        temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        if ((*(u8 *)((s8 *)(temp_a0) + (0x2B4))) != 0) {
            var_s1 = D_800c76b0.unk19D3C;
        } else {
            var_s1 = &D_800e1130;
        }
        temp_v1 = (*(u16 *)((s8 *)(temp_a0) + (0x66)));
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = temp_v1;
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) == 3) {
            s32 r = func_80033604() & 1;
            s32 cur = (*(u16 *)((s8 *)(arg0) + (0x1F6))) + 0x400;
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = cur + (r << 0xB);
        } else {
            s32 ang = (s16) temp_v1;
            if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) & 2) {
                (*(s16 *)((s8 *)(arg0) + (0x1F6))) = ang + 0x400;
            } else {
                (*(s16 *)((s8 *)(arg0) + (0x1F6))) = ang - 0x400;
            }
        }
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) += func_80032e74(arg0, (*(s32 *)((s8 *)(var_s1) + (0x28))), (*(s32 *)((s8 *)(var_s1) + (0x30))), 0x100);
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
}
