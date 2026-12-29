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
    u8 *Rdbfr;
    u32 pad04;
    u8 *Rdptr;
    u32 Bfr;
    s32 Incnt;
    u32 pad14;
    u8 *Rdmax;
} LayerData;

extern void ovl02_8017b7e8(void);
extern s32 ovl02_8017b8f4(void);
extern void ovl02_8017b9ec(void);
extern s32 ovl02_D_8018581c;
extern LayerData *ovl02_D_80186c94;

void ovl02_8017bd8c(void) {
    s32 Incnt;

    ovl02_D_80186c94->Bfr = 0;
    Incnt = ovl02_D_80186c94->Incnt;
    Incnt -= 32;
    if (ovl02_D_8018581c && (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax - 4)) {
        while (Incnt <= 24) {
            if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax) {
                ovl02_8017b9ec();
            }
            ovl02_D_80186c94->Bfr |= ovl02_8017b8f4() << (24 - Incnt);
            Incnt += 8;
        }
    } else {
        while (Incnt <= 24) {
            if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                ovl02_8017b7e8();
            }
            ovl02_D_80186c94->Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
            Incnt += 8;
        }
    }
    ovl02_D_80186c94->Incnt = Incnt;
}
