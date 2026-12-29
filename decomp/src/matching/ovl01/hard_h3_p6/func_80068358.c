typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    u8 pad00[0x120];
    s32 x;
    s32 y;
    s32 z;
    u8 pad12C[0x10];
    s16 dx;
    s16 dz;
    u8 pad140[0x74];
    s16 old_x;
    s16 old_z;
} Actor;

typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} ColBox;

s32 func_80068358(Actor *arg0, s32 arg1, ColBox *arg2) {
    s32 az;
    s32 ax;
    u16 w;
    u16 x1;
    u16 d;
    u16 z1;
    s16 x2;
    s16 z2;
    s16 cx;
    s16 cz;
    s32 p1x, p1z, p2x, p2z, ox, oz, d_var, k;
    s32 quad;
    w = arg2->w;
    x1 = arg2->x;
    d = arg2->d;
    z1 = arg2->z;
    az = arg0->z;
    ax = arg0->x;
    x2 = w + x1;
    do { z2 = d + z1; } while (0);
    cx = x1 + (w >> 1);
    cz = z1 + (d >> 1);
    quad = (((u32)(az - cz) >> 30) & 2) | ((u32)(ax - cx) >> 31);

    switch (quad) {
    case 0:
        {
            s32 z2a = z2 + arg1;
            s32 dx_e;
            s32 dz_p;
            d_var = (cz - z2a) * ((ax + arg0->dx) - cx);
            dx_e = (x2 + arg1) - cx;
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - z2a;
            if (dz_p < d_var) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / (z2a - cz);
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                        s32 nz;
                        arg0->x = ax - ox;
                        p1x = (s16)(cx / 18);
                        p1z = (s16)(z2 / 18);
                        p2x = (s16)(x2 / 18);
                        p2z = (s16)(cz / 18);
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) <= 0) {
                            return 1;
                        }
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }

    case 1:
        {
            s32 dz_e = (z2 + arg1) - cz;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + arg0->dx) - ((s16)x1 - arg1));
            dx_e = cx - ((s16)x1 - arg1);
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - cz;
            if (dz_p < d_var) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / dz_e;
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                                                s32 nz;
                        arg0->x = ax + ox;
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        p1z = (s16)(cz / 18);
                        p2x = (s16)(cx / 18);
                        { s32 bx = (s16)arg2->x; p2z = (s16)(z2 / 18); p1x = (s16)(bx / 18); }
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) <= 0) {
                            return 1;
                        }
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }

    case 2:
        {
            s32 z1a = (s16)z1 - arg1;
            s32 dz_e = cz - z1a;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + arg0->dx) - cx);
            dx_e = (x2 + arg1) - cx;
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - z1a;
            if (d_var < dz_p) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / dz_e;
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                        s32 nz;
                        arg0->x = ax + ox;
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        p1x = (s16)(cx / 18);
                        p2x = (s16)(x2 / 18);
                        { s32 bz = (s16)arg2->z; p2z = (s16)(cz / 18); p1z = (s16)(bz / 18); }
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) < 0) {
                            goto revert;
                        }
                        return 1;
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }

    case 3:
        {
            s32 z1a = (s16)z1 - arg1;
            s32 dz_e = z1a - cz;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + arg0->dx) - ((s16)x1 - arg1));
            dx_e = cx - ((s16)x1 - arg1);
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - cz;
            if (d_var < dz_p) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / (cz - z1a);
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                        s32 nz;
                        arg0->x = ax - ox;
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        p1z = (s16)(cz / 18);
                        p1x = (s16)((s16)arg2->x / 18);
                        p2x = (s16)(cx / 18);
                        p2z = (s16)((s16)arg2->z / 18);
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) < 0) {
                            goto revert;
                        }
                        return 1;
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }
    }

revert:
    arg0->x = arg0->old_x;
    arg0->z = arg0->old_z;
    return 1;

ret0:

    return 0;
}