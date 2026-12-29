typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern s32 func_800551e0(void);
extern f32 func_80077adc(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
void func_800592b8(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
            func_80077adc(0x04000001, (unsigned char *)(arg0) + 0x28);
        } else {
            func_80077adc(0x04010001, (unsigned char *)(arg0) + 0x28);
        }
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 0x12;
        (*(s32 *)(arg0)) &= ~4;
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += func_80089d54(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        func_800551e0();
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xED;
        (*(u16 *)((s8 *)(arg0) + (0x1F0))) |= 2;
        return;
    }
}
