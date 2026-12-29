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
extern s32 func_80033604();
extern s32 func_800653d0();
extern s32 func_80065628();
extern s32 func_80089d54();
extern s32 ovl12_801664d8();
extern s32 ovl12_80166980();
extern u8 ovl12_D_80166c80[];
s32 ovl12_801621a0(void *arg0, s32 arg1, s32 arg2) {
    s32 var_s3;
    u16 temp_v0;
    u8 temp_v1;
    void *temp_s2;

    var_s3 = 0;
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    switch (temp_v1) {
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
        (*(s8 *)((s8 *)(temp_s2) + (1))) = 0;
        (*(s8 *)((s8 *)(temp_s2) + (0x15))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        break;
    case 1:
        func_80032b5c(arg0, 0);
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            { s32 r = func_80033604(); u8 v = 3; if (!(r & 0x1F)) v = 2; (*(u8 *)((s8 *)(arg0) + (6))) = v; }
            (*(u8 *)((s8 *)(arg0) + (0x2B4))) = func_80065628();
            if ((*(u8 *)((s8 *)(arg0) + (6))) == 2) {
                (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x5AU;
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
            }
        }
        break;
    case 2:
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F6))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        }
        break;
    case 3:
        var_s3 = func_800653d0(arg0, 0, (*(u8 *)((s8 *)(arg0) + (0x2B4))), 1) & 0xFF;
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x10);
        func_80032b5c(arg0, 0);
        if (!((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    if (((*(u8 *)((s8 *)(temp_s2) + (7))) == 0) && !(func_80033604() & 0x3F)) {
        (*(u8 *)((s8 *)(temp_s2) + (7))) = ovl12_D_80166c80[func_80033604() & 7];
    }
    ovl12_80166980(arg0, 4, 6);
    return var_s3;
}
