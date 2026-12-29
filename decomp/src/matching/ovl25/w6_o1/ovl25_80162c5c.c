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
    s16 x, y, z, pad;
} SVECTOR;

typedef struct {
    u8 pad[0x38];
    u8 f38;
    u8 pad2[0x13F];
} Elem178;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x40];
    Elem178 *f234;
    u8 pad238[0x37];
    u8 f26F;
} Obj_ovl25_80162c5c;

extern s32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80077d18(s32, void *);
extern u8 ovl25_D_80163020[][7];

void ovl25_80162c5c(Obj_ovl25_80162c5c *arg0) {
    SVECTOR vec;
    void *ptr = &arg0->f234[ovl25_D_80163020[arg0->f1AA & 1][0]].f38;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    func_80037780(0x21000, arg0->f66, ptr, &vec);
    arg0->f1F2 = 0xFA;
    arg0->f4 = 0x01050000;
    arg0->f26F |= 0x80;
    if (func_80033604() & 1) {
        func_80077d18(2, arg0);
    } else {
        func_80077d18(3, arg0);
    }
}
