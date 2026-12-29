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
    u8 pad0[1];
    s8 f1;
    u8 pad2[0x19];
    s8 f1B;
    u8 pad1C[6];
    s16 f22;
    u8 pad24[8];
    u8 f2C[0xE];
    u16 f3A;
    u8 pad3C[6];
    s16 f42;
    u8 pad44[0x28];
    s32 f6C;
    u8 pad70[0xC];
} Obj7C;

extern u8 func_80038a20(u32, s16, s32, void *);
extern void func_8003ad94(void);
extern Obj7C *D_800ebb94;
extern Obj7C D_800ebda8[];

void func_8003bac8(void) {
    if (D_800ebb94->f42 >= 4) {
        if (D_800ebb94->f1B != 0) {
            if (D_800ebb94->f1B < 3) {
                u8 id = func_80038a20(D_800ebb94->f3A | 0x0A000000, D_800ebb94->f22, D_800ebb94->f6C, D_800ebb94->f2C);
                if (id < 0xFFU) {
                    D_800ebda8[id].f1B = D_800ebb94->f1B + 1;
                }
            }
        } else {
            u8 id = func_80038a20(D_800ebb94->f3A | 0x0A000000, D_800ebb94->f22, D_800ebb94->f6C, D_800ebb94->f2C);
            if (id < 0xFFU) {
                D_800ebda8[id].f1B = 1;
                D_800ebda8[id].f42 = 1;
            }
        }
        func_8003ad94();
        D_800ebb94->f1 = 0x35;
    } else {
        D_800ebb94->f42++;
    }
}
