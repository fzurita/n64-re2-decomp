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

typedef struct {
    u8 pad[0x182DC];
    s32 (*f182DC)();
} S_c76b0;
extern s32 func_800339dc();
extern s32 func_80069f1c();
extern s32 func_80089d54();
extern void ovl13_80166294();
extern s32 ovl13_801662a8();
extern S_c76b0 D_800c76b0;
extern void (*ovl13_D_80166570[])(s32, s32, s32);
void ovl13_80161ea0(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    void *temp_v0;

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    (*(s16 *)((s8 *)(arg0) + (0x26C))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x268))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x264))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 0xA;
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2B8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2BC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C0))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2CC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2D0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x274))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x276))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
    func_80089d54(arg0, arg1, arg2, 0x200);
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 8;
    (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
    temp_v0 = (void *)((*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0);
    (*(s16 *)((s8 *)(temp_v0) + (0x134))) = 0x60;
    (*(s16 *)((s8 *)(temp_v0) + (0x136))) = 0x60;
    (*(s16 *)((s8 *)(temp_v0) + (0x138))) = 0x200;
    (*(s16 *)((s8 *)(temp_v0) + (0x130))) = 0;
    (*(s16 *)((s8 *)(temp_v0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(temp_v0) + (0x13A))) = 0x138;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x15E;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x212;
    ovl13_80166294(arg0, 0x15E);
    temp_s0 = arg0 + 0x28;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x12C;
    (*(s16 *)((s8 *)(arg0) + (0x25E))) = func_80069f1c(temp_s0, 0xFA, 0x400, 0);
    func_800339dc(arg0 + 0x208, 0, 0xC800C8, 0, temp_s0);
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x08000000);
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x4000) {
        (*(u8 *)((s8 *)(arg0) + (4))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        (*(s8 *)((s8 *)(arg0) + (5))) = (s8) ((*(u8 *)((s8 *)(arg0) + (0x1AB))) & 0xF);
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C6))) | 1);
        ovl13_D_80166570[(*(u8 *)((s8 *)(arg0) + (4)))](arg0, arg1, arg2);
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x40) {
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
    }
    D_800c76b0.f182DC = ovl13_801662a8;
}
