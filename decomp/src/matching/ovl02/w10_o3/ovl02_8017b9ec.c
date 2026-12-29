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
    u8 pad4[4];
    u8 *Rdptr;
    u8 padC[0xC];
    u8 *Rdmax;
} LayerData;

extern u32 ovl02_8017b8f4(void);
extern s32 ovl02_8017b98c(void);
extern u32 ovl02_8017b9bc(void);
extern LayerData *ovl02_D_80186c94;

void ovl02_8017b9ec(void) {
    u32 code;
    s32 l;

    for (;;) {
        code = ovl02_8017b9bc();
        switch (code) {
        case 0x1BA:
            ovl02_D_80186c94->Rdptr += 8;
            break;
        case 0x1E0:
            l = ovl02_8017b98c();
            ovl02_D_80186c94->Rdmax = ovl02_D_80186c94->Rdptr + l;
            while ((code = ovl02_8017b8f4()) == 0xFF) {
            }
            if (code >= 0x40) {
                ovl02_D_80186c94->Rdptr++;
                code = ovl02_8017b8f4();
            }
            if (code >= 0x30) {
                ovl02_D_80186c94->Rdptr += 9;
            } else if (code >= 0x20) {
                ovl02_D_80186c94->Rdptr += 4;
            }
            return;
        case 0x1B9:
            for (l = 0; l < 2048; l++) {
                ovl02_D_80186c94->Rdbfr[l++] = 0;
                ovl02_D_80186c94->Rdbfr[l++] = 0;
                ovl02_D_80186c94->Rdbfr[l++] = 1;
                ovl02_D_80186c94->Rdbfr[l] = 0xB7;
            }
            ovl02_D_80186c94->Rdptr = ovl02_D_80186c94->Rdbfr;
            ovl02_D_80186c94->Rdmax = ovl02_D_80186c94->Rdbfr + 2048;
            return;
        default:
            if (code >= 0x1BB) {
                l = ovl02_8017b98c();
                ovl02_D_80186c94->Rdptr += l;
            }
            break;
        }
    }
}
