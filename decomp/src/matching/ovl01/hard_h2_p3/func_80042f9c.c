typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x, y, z, pad;
} SVec4;

typedef struct {
    u8 pad0[0x16];
    s16 tx;
    u8 pad18[2];
    s16 ty;
    u8 pad1C[2];
    s16 tz;
} Mat42;

extern s32 func_8004276c(void *, void *, void *);
extern Mat42 D_80139a50;
extern SVec4 D_80139a70;
extern SVec4 D_80139a80;
extern SVec4 D_80139a88;
extern SVec4 D_80139a90;
extern u16 D_800efc50;
extern u16 D_800efc52;

void func_80042f9c(SVec4 *arg0, SVec4 *arg1, SVec4 *arg2) {
    SVec4 sp10;

    {
        s32 qx, qy;
        D_80139a70 = *arg2;
        func_8004276c(&D_80139a50, &D_80139a70, &sp10);
        sp10.x += D_80139a50.tx;
        sp10.y += D_80139a50.ty;
        sp10.z += D_80139a50.tz;
        if (sp10.z == 0) {
            sp10.z += 1;
        }
        qx = (s32)(sp10.x * D_800efc50) / sp10.z;
        qy = (s32)(sp10.y * D_800efc52) / sp10.z;
        D_80139a90.z = sp10.z;
        qx += 0xA0;
        D_80139a90.x = qx;
        qy += 0x78;
        D_80139a90.y = qy;
    }

    {
        s32 qx, qy;
        D_80139a70 = *arg1;
        func_8004276c(&D_80139a50, &D_80139a70, &sp10);
        sp10.x += D_80139a50.tx;
        sp10.y += D_80139a50.ty;
        sp10.z += D_80139a50.tz;
        if (sp10.z == 0) {
            sp10.z += 1;
        }
        qx = (s32)(sp10.x * D_800efc50) / sp10.z;
        qy = (s32)(sp10.y * D_800efc52) / sp10.z;
        D_80139a88.z = sp10.z;
        qx += 0xA0;
        D_80139a88.x = qx;
        qy += 0x78;
        D_80139a88.y = qy;
    }

    {
        s32 qx, qy;
        D_80139a70 = *arg0;
        func_8004276c(&D_80139a50, &D_80139a70, &sp10);
        sp10.x += D_80139a50.tx;
        sp10.y += D_80139a50.ty;
        sp10.z += D_80139a50.tz;
        if (sp10.z == 0) {
            sp10.z += 1;
        }
        qx = (s32)(sp10.x * D_800efc50) / sp10.z;
        qy = (s32)(sp10.y * D_800efc52) / sp10.z;
        D_80139a80.z = sp10.z;
        qx += 0xA0;
        D_80139a80.x = qx;
        qy += 0x78;
        D_80139a80.y = qy;
    }
}
