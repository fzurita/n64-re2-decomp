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
    s32 f0;
    s32 f4;
    s32 f8;
} Unk25ef0B;
typedef struct {
    s32 f0;
    Unk25ef0B *f4;
} Unk25ef0A;
extern void func_800879a0(Unk25ef0A *);
extern s32 D_800c52c8;
extern Unk25ef0A D_800c7678;
extern Unk25ef0B D_800c7680;
void func_80025ef0(void) {
    D_800c7680.f8 = 0;
    D_800c7678.f0 = 2;
    D_800c7678.f4 = &D_800c7680;
    D_800c7680.f0 = D_800c52c8;
    func_800879a0(&D_800c7678);
}
