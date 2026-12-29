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
    u8 pad[0x19A3C];
    s32 unk19A3C;
} S_800c76b0;

extern s32 func_800331fc();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80052d10();
extern s32 func_80089d54();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
void ovl26_80163c44(void *arg0, s32 arg1, s32 arg2) {
    u8 *p = (u8 *)&D_800e1130;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08003F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2B8))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB));
        func_800331fc(p, arg1, arg2, 0);
        {
            u16 ang = (*(u16 *)((s8 *)(arg0) + (0x66)));
            (*(s8 *)(p + 5)) = 1;
            (*(s8 *)(p + 6)) = 0;
            (*(s8 *)(p + 7)) = 0;
            (*(s16 *)(p + 0x66)) = ang + 0x800;
        }
        D_800c76b0.unk19A3C |= 0x04000100;
        func_80052bd0(3, 0);
        func_80052bd0(4, 8);
        func_80052bd0(3, 0x14);
        func_80052c6c(0x14, 0xC8, 0);
        func_80052d10(0x1E, 0xC8, 0x32, 0x14);

    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09003F00;
            return;
        }
        return;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        }
        break;
    }
}
