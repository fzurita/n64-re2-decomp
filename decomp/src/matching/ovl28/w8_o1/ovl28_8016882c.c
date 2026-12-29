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

extern s32 func_80033604(void);
extern s32 func_80066288();
extern s8 ovl28_D_80168f4e;
extern s8 ovl28_D_80168f4f;

void ovl28_8016882c(void *arg0, void *arg1) {
    void *p;

    switch (*(u8 *)((s8 *)arg0 + 0x2BD)) {
    case 0:
        *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) += 0x400;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) >= 0x1001) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0x1000;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
            *(u16 *)((s8 *)arg0 + 0x2BE) = 0;
            ovl28_D_80168f4f = 0xE - ((u32)(func_80033604() & 0xFF) % 28U);
            ovl28_D_80168f4e = 0xE - ((u32)(func_80033604() & 0xFF) % 28U);
        }
        break;
    case 1:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) -= *(u16 *)((s8 *)arg0 + 0x2BE);
        *(u16 *)((s8 *)arg0 + 0x2BE) += 0x64;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) < 0) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0;
            *(s8 *)((s8 *)arg0 + 0x2BC) = 0;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 0;
            ovl28_D_80168f4f = 0;
            ovl28_D_80168f4e = 0;
        }
        break;
    }
    func_80066288(arg0, arg1);
}
