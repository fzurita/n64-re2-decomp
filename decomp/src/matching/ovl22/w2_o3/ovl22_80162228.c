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

extern s32 func_80033144();
typedef struct { u8 pad[4]; u32 f4; u8 pad2[0x248]; s32 f250; } D_Struct;
extern D_Struct D_800e1130;
void ovl22_80162228(s32 arg0) {
    s32 temp_v0;
    D_Struct *p = &D_800e1130;
    p->f4 = 0x02000000;
    temp_v0 = func_80033144(p, arg0);
    p->f250 = arg0;
    (*(u8 *)((s8 *)(p) + (5))) += temp_v0;
}
