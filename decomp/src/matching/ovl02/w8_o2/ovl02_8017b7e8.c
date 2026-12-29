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
    s32 Infile;
    u8 *Rdptr;
    u8 pad0C[0x0C];
    s32 Rdmax;
} LayerData;

extern s32 ovl02_8017b50c(s32, LayerData *, s32);
extern s32 ovl02_D_8018581c;
extern LayerData *ovl02_D_80186c94;

void ovl02_8017b7e8(void) {
    s32 Buffer_Level;

    Buffer_Level = ovl02_8017b50c(ovl02_D_80186c94->Infile, ovl02_D_80186c94, 2048);
    ovl02_D_80186c94->Rdptr = ovl02_D_80186c94->Rdbfr;

    if (ovl02_D_8018581c) {
        ovl02_D_80186c94->Rdmax -= 2048;
    }

    if (Buffer_Level < 2048) {
        if (Buffer_Level < 0) {
            Buffer_Level = 0;
        }
        while (Buffer_Level & 3) {
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0;
        }
        while (Buffer_Level < 2048) {
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0;
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0;
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 1;
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0xB7;
        }
    }
}
