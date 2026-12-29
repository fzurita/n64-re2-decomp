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
    u8 pad[8];
    s32 unk8;
    s16 unkC;
} Struct_800e9174;
extern Struct_800e9174 D_800e9174;
void func_80052bbc(s32 arg0, s16 arg1) {
    Struct_800e9174 *p = &D_800e9174;
    p->unk8 = arg0;
    p->unkC = arg1;
}
