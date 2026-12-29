typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad00[0x0C];
    u32 f0C;
} Obj;

typedef struct {
    u8 pad00[0x0E];
    s16 f0E;
    Obj *f10;
} Sub;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0x24C];
    Sub sub;
} Work;

extern s32 func_8006a42c(void *, Obj *);
extern Obj *D_800e1068[];

s32 ovl17_80166b94(Work *arg0) {
    Obj **p;
    Sub *s;
    s32 r;
    s32 ry;

    p = D_800e1068;
    s = &arg0->sub;
    while (*p != NULL) {
        r = func_8006a42c(&arg0->f28, *p);
        s->f10 = *p++;
        s->f0E = r << 10;
        ry = (arg0->rot_y + 0x200) & 0xC00;
        if (s->f0E == ry && s->f10->f0C >= (u32)(-arg0->f2C / 1800)) {
            return (u16)r + 1;
        }
    }
    return 0;
}
