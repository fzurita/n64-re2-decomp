typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);
extern f32 func_80048060(f32);
static __inline__ void set_row(f32 *r, f32 a, f32 b, f32 c) { r[0] = a; r[1] = b; r[2] = c; }
static __inline__ f32 dot3(f32 *a) { return a[0] * a[0] + a[1] * a[1] + a[2] * a[2]; }
void func_80048d90(f32 dst[3][3], f32 *axis, f32 angle) {
    f32 len2 = dot3(axis);
    if (len2 < 1e-11f) {
        set_row(dst[0], 1.0f, 0.0f, 0.0f);
        set_row(dst[1], 0.0f, 1.0f, 0.0f);
        set_row(dst[2], 0.0f, 0.0f, 1.0f);
    } else {
        f32 x = axis[0];
        f32 y = axis[1];
        f32 z = axis[2];
        f32 c, t;
        if (len2 > 1.000001f || len2 < 0.99999f) {
            f32 inv = func_80048060(dot3(axis));
            x *= inv;
            y *= inv;
            z *= inv;
        }
        c = func_80006be0(angle);
        t = 1.0f - c;
        if (x == 0.0f) {
            f32 ty = t * y, tz = t * z, s;
            dst[0][0] = c; dst[1][1] = ty * y + c; dst[2][2] = tz * z + c;
            s = func_8000d050(angle);
            dst[0][1] = s * z; dst[1][0] = -s * z; dst[0][2] = -s * y; dst[2][0] = s * y; dst[1][2] = ty * z; dst[2][1] = ty * z;
        } else if (y == 0.0f) {
            f32 tx = t * x, tz = t * z, s;
            dst[1][1] = c; dst[0][0] = tx * x + c; dst[2][2] = tz * z + c;
            s = func_8000d050(angle);
            dst[0][1] = s * z; dst[1][0] = -s * z; dst[0][2] = tx * z; dst[2][0] = tx * z; dst[1][2] = s * x; dst[2][1] = -s * x;
        } else if (z == 0.0f) {
            f32 tx = t * x, ty = t * y, s;
            dst[2][2] = c; dst[0][0] = tx * x + c; dst[1][1] = ty * y + c;
            s = func_8000d050(angle);
            dst[0][1] = tx * y; dst[1][0] = tx * y; dst[0][2] = -s * y; dst[2][0] = s * y; dst[1][2] = s * x; dst[2][1] = -s * x;
        } else {
            f32 tx, ty, tz, s;
            tx = t * x;
            dst[0][0] = tx * x + c;
            ty = t * y;
            dst[1][1] = ty * y + c;
            tz = t * z;
            dst[2][2] = tz * z + c;
            s = func_8000d050(angle);
            dst[0][1] = tx * y + s * z; dst[1][0] = tx * y - s * z;
            dst[0][2] = tx * z - s * y; dst[2][0] = tx * z + s * y;
            dst[1][2] = ty * z + s * x; dst[2][1] = ty * z - s * x;
        }
    }
}