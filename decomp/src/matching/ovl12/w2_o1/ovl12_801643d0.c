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

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80033604();
extern s32 func_80033648();
extern s32 func_80089d54();
extern u8 ovl12_D_80166ddc[];
void ovl12_801643d0(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((ovl12_D_80166ddc[func_80033604() & 7] << 0x18) + 0xF00);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(u8 *)((s8 *)(arg0) + (0x206))) = (u8) ((func_80033604() & 3) + 1);
        
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x206))) - 1;
            (*(u8 *)((s8 *)(arg0) + (0x206))) = temp_v0;
            if ((temp_v0 << 0x18) == 0) {
                (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            } else {
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((ovl12_D_80166ddc[func_80033604() & 7] << 0x18) + 0xF00);
            }
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 0xB) {
            func_80032b5c(arg0, 0);
        }
        break;
    }
    func_80033648(arg0);
}
