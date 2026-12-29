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

extern s32 ovl27_80163b24();
extern s32 ovl27_D_80163d74;
void ovl27_80162064(void *arg0) {
    s32 temp_a1;
    u8 temp_a0;
    void *temp_a2;

    ((s32 (*)()) (&ovl27_D_80163d74)[(*(u8 *)((s8 *)(arg0) + (5)))])();
    if (((*(u8 *)((s8 *)(arg0) + (0x2C8))) == 0) && (temp_a2 = (*(s32 *)((s8 *)(arg0) + (0x250))) + 0x2B4, temp_a0 = (*(u8 *)((s8 *)(temp_a2) + (0xD))), (temp_a0 != 0)) && (temp_a1 = ((temp_a0 & 0x7F) - 1) & 0xFF, ((*(u8 *)((s8 *)(arg0) + (5))) != temp_a1))) {
        if (temp_a0 & 0x80) {
            if ((*(u8 *)((s8 *)(temp_a2) + (0xF))) != (*(u8 *)((s8 *)(arg0) + (0x2B4)))) {
                return;
            }
            goto block_7;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) & (*(u8 *)((s8 *)(temp_a2) + (0xF)))) {
block_7:
            ovl27_80163b24(arg0, temp_a1, temp_a2);
        }
    }
}
