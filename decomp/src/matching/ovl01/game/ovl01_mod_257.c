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
    u8 pad0[0x19A3C];
    u32 f_19a3c;
    u8 pad1[0x1C];
    s32 f_19a5c;
} S_800c76b0;

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[0x10E];
} S_112;

extern void func_80025d60(void);
extern void func_80052df4(void);
extern S_800c76b0 D_800c76b0;
extern s32 D_800e90f8;
extern volatile s32 D_801344b0;
extern S_112 D_80134510[];
extern s32 D_80135c9c;
extern s32 D_8018547c;

void func_8009f320(s32 arg0) {
    s32 mask;
    s32 flag;
    s32 da = arg0, db = mask;

    mask = (D_800c76b0.f_19a5c < 0) ? 0x2000 : 0x1000;
    D_801344b0 = 0;
    while ((da ^= db, db ^= da, da ^= db, db ^= da, D_80134510[D_801344b0].f0 != arg0) || !(D_80134510[D_801344b0].f2 & mask)) {
        D_801344b0++;
        if (D_801344b0 >= D_80135c9c) {
            break;
        }
    }
    flag = (D_8018547c != 0 && (D_80134510[D_801344b0].f2 & 0x20));
    if (!flag) {
        D_8018547c = 0;
        D_800c76b0.f_19a3c = (D_800c76b0.f_19a3c | 0x200) & ~0x8000;
        func_80025d60();
        func_80052df4();
        D_800e90f8 = 1;
    }
}
