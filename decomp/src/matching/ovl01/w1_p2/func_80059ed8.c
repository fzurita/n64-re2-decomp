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
    u8 pad0[0x1F0];
    u16 f1f0;
    u16 f1f2;
    u8 pad1[0xA];
    s16 f1fe;
} Unk59ed8;
extern Unk59ed8 D_800e1130;
void func_80059ed8(s32 arg0) {
    D_800e1130.f1f2 += arg0;
    D_800e1130.f1f0 &= 0xEFFF;
    if ((s16)D_800e1130.f1f2 > D_800e1130.f1fe) {
        D_800e1130.f1f2 = D_800e1130.f1fe;
    }
}
