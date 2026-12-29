typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
extern s32 ovl17_8016703c();
void ovl17_80165930(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C090000;
    (*(s32 *)((s8 *)(arg0) + (0x2C))) += 0x320;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) { ovl17_8016703c(arg0, 0, 0); }
}
