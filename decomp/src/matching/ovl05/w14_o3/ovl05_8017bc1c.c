typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25C];
        u16 f25C;
        u8 pad25E[0xA];
        u32 f268;
        u8 pad26C[0x2CD];
        u8 f539;
        u8 pad53A[0x1502];
        s32 f1A3C;
    } s18000;
    u8 pad19A40[0x65C0];
    struct {
        u8 pad0[0x148E];
        u8 f148E;
    } s20000;
} GameState;

typedef struct {
    u8 f0;
    u8 f1;
} Pair2;

typedef struct {
    u8 f0;
    u8 pad1[7];
} Entry8;

extern void func_80077adc(s32, s32);
extern void ovl05_8017b410(void);
extern void ovl05_8017dc48(s32, u8, u8);
extern GameState D_800c76b0;
extern u8 D_80119e73;
extern u8 D_80119e74;
extern Pair2 ovl05_D_8017de20[];
extern Entry8 ovl05_D_8017df58[];
extern u8 ovl05_D_8017e5bd;
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c1;
extern u8 ovl05_D_8017e5c3;
extern u8 ovl05_D_8017e5c4[];
extern u8 ovl05_D_8017e5c5;
extern u8 ovl05_D_8017e5c9;
extern u8 ovl05_D_8017e5ca;
extern u8 ovl05_D_8017e5cc;
extern u8 ovl05_D_8017e5cd;
extern u32 ovl05_D_8017e5d0;

void ovl05_8017bc1c(void) {
    ovl05_8017b410();
    if (D_800c76b0.s18000.f268 & 0x2000) {
        ovl05_D_8017e5bf |= 4;
        ovl05_D_8017e5c9 = 2;
        func_80077adc(0x04050000, 0);
    } else if (D_800c76b0.s18000.f268 & 0x1000) {
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
            ovl05_D_8017e5bf |= 4;
            ovl05_D_8017e5c9 = 2;
            func_80077adc(0x04050000, 0);
        } else {
            ovl05_D_8017e5bf |= 8;
            ovl05_D_8017e5c9 = 2;
            func_80077adc(0x04060000, 0);
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017e5cd = ovl05_D_8017e5c4[ovl05_D_8017e5cc] + 1;
            switch (ovl05_D_8017e5cd) {
            case 0:
                break;
            case 1:
                ovl05_D_8017e5bd = ovl05_D_8017e5c5 = D_800c76b0.s20000.f148E;
                break;
            case 2:
                ovl05_D_8017e5c1 = 1;
                ovl05_D_8017e5c3 = 0;
                ovl05_8017dc48(0, D_80119e74, ovl05_D_8017e5cd);
                ovl05_8017dc48(3, D_80119e73, ovl05_D_8017e5cd);
                if (D_800c76b0.s18000.f539 != 0) {
                    ovl05_D_8017e5c4[ovl05_D_8017e5cd] = 4;
                } else {
                    ovl05_D_8017e5c4[ovl05_D_8017e5cd] = 0;
                }
                break;
            case 3:
            case 4:
                ovl05_D_8017e5c4[ovl05_D_8017e5cd] = 0;
                break;
            }
        }
    } else if (D_800c76b0.s18000.f1A3C < 0) {
        if (D_800c76b0.s18000.f25C & 0x1000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
            ovl05_D_8017e5c4[ovl05_D_8017e5cc]--;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 0xFF) {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
            } else {
                func_80077adc(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25C & 0x4000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
            ovl05_D_8017e5c4[ovl05_D_8017e5cc]++;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 5) {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 4;
            } else {
                func_80077adc(0x04040000, 0);
            }
        }
    }
}
