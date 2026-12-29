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

extern s32 func_80036c68();
void ovl22_801655d8(void *arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x10))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x10))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        func_80036c68(arg0, 0, 0, 0);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
        
    case 1:
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
block_11:
            func_80036c68(arg0, 0, 0, 0);
            if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 2) {
                (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            }
        }
        return;
    case 2:
        goto block_11;
    }
}
