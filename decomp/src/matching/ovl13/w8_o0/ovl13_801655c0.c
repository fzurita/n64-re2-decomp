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

extern s32 func_80033604();
extern s32 func_800341dc();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 D_800c76b0;
void ovl13_801655c0(void *arg0, s32 arg1, s32 arg2) {
    s32 var_v1;
    u8 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000700;
        (*(s32 *)(arg0)) |= 2;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (func_80033604() & 0x1F) + 0x19;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (*(u8 *)((s8 *)(arg0) + (0x2B5)));
        func_800341dc((*(s32 **)((s8 *)(arg0) + (0x208))), D_800c76b0);
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (4))) = 0x190U;
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (6))) = 0x190U;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;

    case 1:
        temp_v0_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0_2;
        if (temp_v0_2 == 0xFF) {
            if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0x5B) {
                (*(u8 *)((s8 *)(arg0) + (0x1E9))) = 0xBU;
                (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 6;
            } else {
                if (func_80033604() & 1) {
                    (*(u8 *)((s8 *)(arg0) + (0x1E9))) = 0U;
                    (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0xC;
                } else {
                    (*(u8 *)((s8 *)(arg0) + (0x1E9))) = 0xBU;
                    (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 7;
                }
            }
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) != 0) {
            temp_v1_2 = (*(s32 **)((s8 *)(arg0) + (0x208)));
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) -= 1;
            (*(u16 *)((s8 *)(temp_v1_2) + (4))) += 0xA;
            temp_v1_3 = (*(s32 **)((s8 *)(arg0) + (0x208)));
            (*(u16 *)((s8 *)(temp_v1_3) + (6))) += 0xA;
            return;
        }
        return;
    case 2:
        var_v1 = 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0x5B) {
            temp_v0_3 = (*(u8 *)((s8 *)(arg0) + (0x2B6))) + 1;
            (*(u8 *)((s8 *)(arg0) + (0x2B6))) = temp_v0_3;
            var_v1 = ((temp_v0_3 & var_v1) == 0);
        }
        if (var_v1 != 0) {
            if (((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0) && (func_80033604() & 1)) {
                if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x5A) {
                    func_80077d18(3, arg0);
                }
            }
            func_80089d54(arg0, arg1, arg2, 0x200);
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) -= 1;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) == 0) {
            s32 r = (func_80033604() & 0xF) + 0xA;
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) += r;
            if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0x97) {
                (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
                return;
            }
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (*(u8 *)((s8 *)(arg0) + (0x1F5)));
        }
        break;
    }
}
