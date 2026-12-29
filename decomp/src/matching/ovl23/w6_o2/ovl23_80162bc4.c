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
    u8 pad[0x18264];
    u32 f18264;
} S_800c76b0;

extern void ovl23_80162a18();
extern S_800c76b0 D_800c76b0;
extern s32 ovl23_D_80166654;
extern u8 ovl23_D_80166657;
extern s32 ovl23_D_80166658;
void ovl23_80162bc4(void *arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C4)));
    switch (temp_v1) {
    case 0:
        ovl23_D_80166654 = (s32) (*(u8 *)((s8 *)(arg0) + (0x26E)));
        ovl23_80162a18(arg0, 1, 0, 6, 0x2000, 3);
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = ovl23_80162bc4;
        (*(u8 *)((s8 *)(arg0) + (0x2C4)))++;
        return;
    case 4:
    case 7:
    case 10:
        ovl23_D_80166658 = (s32) (*(u8 *)((s8 *)(arg0) + (0x26E)));
        (*(u8 *)((s8 *)(arg0) + (0x26E))) = ovl23_D_80166657;
        if (D_800c76b0.f18264 & 0x40) {
            ovl23_80162a18(arg0, 1, 0, 6, 0x1800, 3);
        }
        (*(u8 *)((s8 *)(arg0) + (0x26E))) = (*(u8 *)((s8 *)(&ovl23_D_80166658) + (3)));
        if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0xA) {
            (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
        }
    default:
        (*(u8 *)((s8 *)(arg0) + (0x2C4)))++;
        return;
    }
}
