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
    u8 pad[8];
    u16 f8;
    u16 fA;
} Item29;
extern s32 func_80033604();
extern s32 func_80037780();
extern Item29 ovl22_D_80166704[];
extern Item29 *ovl22_D_80166908;
void ovl22_801629bc(void *arg0) {
    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0) {
        ovl22_D_80166908 = ovl22_D_80166704;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = ovl22_801629bc;
        (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
        return;
    }
    do {
        if (!(ovl22_D_80166908->fA & 2)) {
            temp_s0 = temp_s3 + (ovl22_D_80166908->f8 * 0x178) + 0x38;
            func_80037780((((func_80033604() & 0xFF) * 2) + 0x1000) | 0x06000000, 0, temp_s0, ovl22_D_80166908);
        }
    } while ((ovl22_D_80166908++)->fA & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0x18) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
}
