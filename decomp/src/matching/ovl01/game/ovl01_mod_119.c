typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

extern s32 func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);

extern MATRIX D_80139a50;
extern SVECTOR D_80139a70;
extern s16 D_80139a78;
extern SVECTOR D_80139a80;
extern u16 D_800efc50;
extern u16 D_800efc52;
extern f32 D_800efc54;
extern f32 D_800efc58;

void func_80042de0(SVECTOR *arg0) {
    SVECTOR sv;
    s32 sx;
    s32 sy;
    f32 fz;
    f32 z;

    D_80139a70 = *arg0;
    func_8004276c(&D_80139a50, &D_80139a70, &sv);
    sv.vx += D_80139a50.t[0];
    sv.vy += D_80139a50.t[1];
    sv.vz += D_80139a50.t[2];
    if (sv.vz == 0) {
        sv.vz++;
    }
    sx = (sv.vx * D_800efc50) / sv.vz;
    sy = (sv.vy * D_800efc52) / sv.vz;
    D_80139a80.vz = sv.vz;
    fz = (f32)(-sv.vz);
    z = (fz * D_800efc54 + D_800efc58) / -fz;
    D_80139a80.vx = sx + 160;
    D_80139a80.vy = sy + 120;
    D_80139a78 = (fz < -250.0f) ? (s16)(z * 16352.0f + 16352.0f) : -1;
}
