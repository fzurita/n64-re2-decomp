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
    u32 flags;
    u8 pad4[6];
    u16 fA;
    u8 padC[0x35C];
} Obj_368;
typedef struct {
    u8 pad0[2];
    u8 count;
} Sub_1827C;
typedef struct {
    u8 pad0[0x1827C];
    Sub_1827C *f1827C;
    u8 pad1[0xC];
    Obj_368 **f1828C;
} S_800c76b0;
extern S_800c76b0 D_800c76b0;
extern u16 D_800e113a;
extern Obj_368 D_800e18f8[];
void func_8006d384(void) {
    Obj_368 **pp;
    Obj_368 *p;
    Obj_368 *end;
    D_800e113a = 0xFFFF;
    for (pp = (Obj_368 **)((u8 *)&D_800e113a + 0x2B6); pp != D_800c76b0.f1828C; pp++) {
        if ((*pp)->flags & 1) {
            (*pp)->fA = 0xFFFF;
        }
    }
    p = D_800e18f8;
    end = p + D_800c76b0.f1827C->count;
    for (; p < end; p++) {
        if (p->flags & 1) {
            p->fA = 0xFFFF;
        }
    }
}
