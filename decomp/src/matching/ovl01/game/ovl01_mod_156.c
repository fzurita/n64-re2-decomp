typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad[0x80];
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8c;
    s32 f90;
    s32 f94;
} Unk551e0;
extern f32 func_80047d70(f32, f32);
extern f32 D_8010dd6c;
extern Unk551e0 D_80131550;
void func_800551e0(void) {
    s32 dy = D_80131550.f94 - D_80131550.f88;
    s32 dx = D_80131550.f8c - D_80131550.f80;
    D_8010dd6c = func_80047d70((f32)dx, (f32)dy);
}
