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
    u8 f0;
    u8 f1;
} Pair2;

extern Pair2 D_8011a860[];
extern s32 D_80124838;

void func_8007a7e4(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a2;
    void *temp_v1;

    var_a2 = 7;
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x200) {
        do {
            temp_v1 = (void *)((*(s32 *)((s8 *)(arg0) + (0x234))) + (D_8011a860[var_a2 - 1].f0 * 0x178));
            if ((*(s16 *)((s8 *)(temp_v1) + (0x11C))) == 0) {
                temp_v0 = (*(s32 *)((s8 *)(temp_v1) + (0x60))) + 0x10101;
                (*(s32 *)((s8 *)(temp_v1) + (0x60))) = temp_v0;
                if ((temp_v0 & 0xFFFFFF) == 0x404040) {
                    (*(s16 *)((s8 *)(temp_v1) + (0x11C))) = 1;
                }
            }
            if ((*(s16 *)((s8 *)(temp_v1) + (0x11C))) == 1) {
                temp_v0_2 = (*(s32 *)((s8 *)(temp_v1) + (0x60))) + 0xFFFEFEFF;
                (*(s32 *)((s8 *)(temp_v1) + (0x60))) = temp_v0_2;
                if (!(temp_v0_2 & 0xFFFFFF)) {
                    (*(s16 *)((s8 *)(temp_v1) + (0x11C))) = 2;
                    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFDFF);
                    (*(s32 *)((s8 *)(temp_v1) + (4))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (4))) & ~2);
                }
            }
            var_a2 -= 1;
        } while (var_a2 != 0);
        temp_v0_3 = D_80124838 - 2;
        D_80124838 = temp_v0_3;
        if (temp_v0_3 < 0) {
            D_80124838 = 0;
        }
    }
}
