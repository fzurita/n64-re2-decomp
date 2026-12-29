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
extern s32 func_80032dbc();
extern s32 func_800334c8();
extern s32 func_80033604();
extern s32 func_80089d54();
void ovl11_80164964(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 7) + 7);
        func_800334c8(arg0, arg1, arg2, 0);
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = (s8) (func_80033604() & 0xF);
        func_800334c8(arg0, arg1, arg2, 0);
        
    case 1:
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) >= 0x15) {
            func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x18);
            temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
            if ((s16) temp_v0 == -1) {
                func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x18);
                (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 7) + 7);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        return;
    }
}
