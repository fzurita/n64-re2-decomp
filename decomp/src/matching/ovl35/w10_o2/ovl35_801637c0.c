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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

extern s32 func_80033604(void);
extern s32 func_80077d18();
extern s32 func_80089d54();
extern void ovl35_80162564();
extern s32 ovl35_801664b0();

void ovl35_801637c0(void *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    s32 pad[8];

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((s8 *)arg0 + 0x1F6) = 6;
        *(s8 *)((s8 *)arg0 + 0x206) = 0xF;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BC) = 1;
        *(s8 *)((s8 *)arg0 + 0x207) = -8;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000F00;
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        ovl35_80162564(arg0);
    case 1:
        if (*(u8 *)((s8 *)arg0 + 7) == 0) {
            *(s32 *)((s8 *)arg0 + 0x2C) -= 0x6F;
            if (*(s32 *)((s8 *)arg0 + 0x2C) <= *(s16 *)((s8 *)arg0 + 0x25E) - 0x30F) {
                *(u8 *)((s8 *)arg0 + 7) = 1;
            }
        } else {
            *(s32 *)((s8 *)arg0 + 0x2C) += *(s8 *)((s8 *)arg0 + 0x207);
            if (*(s8 *)((s8 *)arg0 + 0x206) == 0xF || *(s8 *)((s8 *)arg0 + 0x206) == 7) {
                func_80077d18(5, arg0);
            }
            if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
                *(s8 *)((s8 *)arg0 + 0x206) = 0xF;
                {
                    s32 neg = *(s8 *)((s8 *)arg0 + 0x207);
                    *(s8 *)((s8 *)arg0 + 0x207) = -neg;
                }
                if (--(*(s16 *)((s8 *)arg0 + 0x1F6)) == 0) {
                    *(u8 *)((s8 *)arg0 + 6) = 2;
                    *(s32 *)((s8 *)arg0 + 0x1E8) = 0xF00;
                }
            }
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(s16 *)((s8 *)arg0 + 0x1F6) < 6) {
            sv1.vx = *(s16 *)((s8 *)arg0 + 0x2A);
            sv1.vy = *(s16 *)((s8 *)arg0 + 0x2E);
            sv1.vz = *(s16 *)((s8 *)arg0 + 0x32);
            sv2.vx = 0x400 - ((func_80033604() & 0xFF) * 0x10);
            {
                s32 off = ((func_80033604() & 0x1F) * 8) + 0x32;
                sv2.vy = *(s16 *)((s8 *)arg0 + 0x25E) - off;
            }
            sv2.vz = ((func_80033604() & 0xFF) * 0x10) - 0x600;
            ovl35_801664b0(arg0, 5, &sv1, &sv2);
        }
        break;
    case 2:
        if (*(s32 *)((s8 *)arg0 + 0x2C) < *(s16 *)((s8 *)arg0 + 0x25E)) {
            *(s32 *)((s8 *)arg0 + 0x2C) += 0x6F;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s8 *)((s8 *)arg0 + 0x2BC) = 0;
            *(s8 *)((s8 *)arg0 + 5) = 1;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s32 *)((s8 *)arg0 + 0x2C) = *(s16 *)((s8 *)arg0 + 0x25E);
        }
        break;
    }
}
