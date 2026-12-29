typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
extern void (*ovl33_D_80167290[][9])(void *, s32, s32);
void ovl33_80165ad8(void *arg0, s32 arg1, s32 arg2) {
    ovl33_D_80167290[(*(u8 *)((s8 *)(arg0) + (5))) - 1][(*(u8 *)((s8 *)(arg0) + (0x26E)))](arg0, arg1, arg2);
}
