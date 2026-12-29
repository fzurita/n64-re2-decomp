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
    u8 pad04[0x174];
} Part;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x8A];
    Part *parts;
    u8 pad238[0x88];
    u8 f2C0;
} Work;

typedef struct {
    u8 pad00[0x1962];
    u8 f1962;
} GStateE7;

extern s32 func_80033604(void);
extern void ovl17_8016577c(Work *, s32, s32);
extern void ovl17_8016703c(Work *, u8, u8);
extern void ovl17_801679c8(Work *, s32);
extern GStateE7 D_800e76b0;

void ovl17_80166428(Work *arg0, s32 arg1, s32 arg2) {
    u32 i;
    s32 id;
    s32 kind;
    Part *p;
    u32 flags;

    if (arg0->f06 == 0) {
        if (arg0->f2C0 == 0) {
            kind = 4;
            if (arg0->f1A8 != 0) {
                kind = 5;
            }
            ovl17_8016703c(arg0, 0, kind);
            for (i = 0; i < 4; i++) {
                id = (func_80033604() & 0xF) + 3;
                p = arg0->parts;
                p += id;
                flags = p->flags;
                if ((flags & 1) && (!(D_800e76b0.f1962 & 8) || !(flags & 0x4A))) {
                    ovl17_8016703c(arg0, id, kind);
                    ovl17_8016703c(arg0, id, 5);
                }
            }
            ovl17_801679c8(arg0, 0x202F2F);
        }
    }
    ovl17_8016577c(arg0, arg1, arg2);
}
