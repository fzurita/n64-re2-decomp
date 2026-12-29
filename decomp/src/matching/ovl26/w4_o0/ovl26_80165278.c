typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
extern s32 ovl26_80164e88();
extern s32 ovl26_80166b98();
s32 ovl26_80165278(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        if ((((u8)((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3)) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x2D9))) != 0)) {
            ovl26_80166b98(arg0, 0xB, 2);
        } else {
            ovl26_80166b98(arg0, 5, 2);
        }
    }
    return ovl26_80164e88(arg0, arg1, arg2);
}
