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

extern s32 func_80037c50();
extern f32 func_80077d18();
extern s32 func_80089d54();
void ovl36_80162408(void *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    u16 temp_v0;
    u8 temp_v1;
    s32 p;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01003F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x1EU;

    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            return;
        }
        return;
    case 2:
        p = (*(s32 *)((s8 *)(arg0) + (0x234)));
        (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
        sv1.vx = 0;
        sv1.vy = 0;
        sv1.vz = 0;
        sv2.vx = 0;
        sv2.vy = 0;
        sv2.vz = 0;
        func_80037c50(0x2B001000, (*(s16 *)((s8 *)(arg0) + (0x66))), p + 0x328, &sv1, &sv2);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        func_80077d18(0, arg0);

    case 3:
        func_80089d54(arg0, arg1, arg2, 0x40);
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
}
