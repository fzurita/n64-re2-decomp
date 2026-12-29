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
    u16 f0;
    u8 pad[0x110];
} S_80134510;

extern void func_800b21a8(void);
extern void func_800b431c();
extern void ovl02_801806cc();
extern s32 D_801344b0;
extern S_80134510 D_80134510[];
extern volatile s32 ovl02_D_80185480;
extern volatile s32 ovl02_D_80185484;
extern volatile s32 ovl02_D_80185488;
void ovl02_80180958(void) {
    if (ovl02_D_80185480 != -1) {
        func_800b431c(ovl02_D_80185480);
        ovl02_D_80185480 = -1;
    }
    if (ovl02_D_80185484 != -1) {
        func_800b431c(ovl02_D_80185484);
        ovl02_D_80185484 = -1;
    }
    if (ovl02_D_80185488 != -1) {
        ovl02_801806cc(ovl02_D_80185488);
        ovl02_D_80185488 = -1;
    }
    if (D_80134510[D_801344b0].f0 == 3) {
        func_800b21a8();
    }
}
