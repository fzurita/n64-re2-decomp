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

extern s32 func_80036290();
extern s32 func_80036694();
extern s32 func_80040e58();
extern s32 func_800424ec();
extern s32 D_800eb414;
extern s32 D_800eb4a8;
extern s32 D_800eb53c;
extern s32 D_800eb604;
extern s32 D_800eb684;

void func_80035c9c(void *arg0) {
    u8 pad[32];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s3;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s3 = temp_s0 + 0x38;
    func_800424ec(temp_s1, temp_s0 + 8, temp_s3);
    temp_s1_2 = temp_s0 + 0x1B0;
    func_800424ec(temp_s3, temp_s0 + 0x180, temp_s1_2);
    func_800424ec(temp_s1_2, temp_s0 + 0x2F8, temp_s0 + 0x328);
    func_800424ec(temp_s1_2, temp_s0 + 0x760, temp_s0 + 0x790);
    func_800424ec(temp_s3, temp_s0 + 0xD40, temp_s0 + 0xD70);
    func_800424ec(temp_s3, temp_s0 + 0x11A8, temp_s0 + 0x11D8);
    func_80036290(arg0, temp_s0, &D_800eb414);
    func_80036290(arg0, temp_s0, &D_800eb4a8);
    func_80036290(arg0, temp_s0, &D_800eb53c);
    func_80036290(arg0, temp_s0, &D_800eb604);
    func_80036290(arg0, temp_s0, &D_800eb684);
    func_80036694(arg0);
}
