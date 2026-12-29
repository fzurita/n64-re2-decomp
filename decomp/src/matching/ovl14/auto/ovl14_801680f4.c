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

extern s32 func_80036d14();
extern s32 func_80077d18();
extern s32 ovl14_80162ba4();
extern s32 ovl14_D_80168bf4;
void ovl14_801680f4(void *arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        func_80077d18(8, arg0);
        ovl14_80162ba4(arg0, (s32 *)((unsigned char *)&ovl14_D_80168bf4 + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80036d14(arg0, 0x1D, 0xF, 0));
        if ((*(s16 *)((s8 *)(arg0) + (0x2D6))) < -0x64) {
            (*(s16 *)((s8 *)(arg0) + (0x2D6))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2D6))) + 0x19);
            return;
        }
        return;
    case 2:
        (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        break;
    }
}
