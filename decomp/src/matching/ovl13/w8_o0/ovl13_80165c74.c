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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

extern s32 func_80033604();
extern s32 func_8006a42c();
extern s32 ovl13_80165c68();
void ovl13_80165c74(void *arg0) {
    SVECTOR sv;
    s32 temp_v1;
    s32 temp_v1_2;
    u32 temp_s1;

    temp_s1 = (*(u16 *)((s8 *)(arg0) + (0x66))) & 0xFFF;
    if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2B9))) == 0) {
            if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) >= 0xE7) {
                sv.vx = (*(s16 *)((s8 *)(arg0) + (0x2A)));
                sv.vy = (*(s16 *)((s8 *)(arg0) + (0x2E)));
                sv.vz = (*(s16 *)((s8 *)(arg0) + (0x32)));
                temp_v1 = func_8006a42c(&sv, (*(s32 *)((s8 *)(arg0) + (0x1B0)))) & 0xFFFF;
                if (temp_v1 == 2) {
                    if ((u32) (temp_s1 - 0x80) >= 0xF01U) {
                        ovl13_80165c68(arg0, 0xA);
                    }
                } else {
                    temp_v1_2 = temp_v1 << 0xA;
                    if (((u32) ((temp_v1_2 + 0x780) & 0xFFF) < temp_s1) && (temp_s1 < (u32) ((temp_v1_2 + 0x880) & 0xFFF))) {
                        ovl13_80165c68(arg0, 0xA);
                    }
                }
            }
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2B9))) >= 0xBU) {
            if ((func_80033604() & 0x7F) == 0) {
                ovl13_80165c68(arg0, 7);
            } else {
                ovl13_80165c68(arg0, 8);
            }
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) >= 0x65) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) -= 4;
        }
        (*(u8 *)((s8 *)(arg0) + (0x2B9))) += 1;
        return;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2B9))) = 0U;
}
