typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
void ovl17_80166c70(s32 arg0, s32 arg1) {
    s16 var_a2 = arg1;
    void *temp_a3 = (void *)(arg0 + 0x2B4);
    u8 temp_v1 = (*(u8 *)((s8 *)(temp_a3) + (0x18)));
    if (temp_v1 & 1) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) += arg1;
    } else {
        if (!(temp_v1 & 2)) {
            var_a2 = -arg1;
        }
        (*(u16 *)((s8 *)(arg0) + (0x64))) += var_a2;
    }
    (*(u16 *)((s8 *)(temp_a3) + (0xE))) += var_a2;
}