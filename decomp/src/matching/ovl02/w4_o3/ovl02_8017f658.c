typedef signed char s8; typedef int s32;
typedef struct { s8 a; s8 b; } Pair;
extern s32 ovl02_8017bbb0(); extern s32 ovl02_8017bbe8();
extern Pair ovl02_D_80184c64[]; extern s32 ovl02_D_80185780;
s32 ovl02_8017f658(void) {
    s32 v;
    if ((v = ovl02_8017bbb0(3)) == 0) {
        ovl02_D_80185780 = 1;
        return 0;
    }
    ovl02_8017bbe8(ovl02_D_80184c64[v].b);
    return ovl02_D_80184c64[v].a;
}