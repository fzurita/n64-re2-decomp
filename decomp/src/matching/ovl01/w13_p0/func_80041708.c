/* @rodata_f32 0x39800000=D_800b8808 */
/* @rodata_f32 0x3f800000=D_800b880c */
/* @rodata_f32 0x45800000=D_800b8810 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern f32 sqrtf(f32);

void func_80041708(s16 *arg0, s16 *arg1) {
    f32 m[9];
    f32 inv;

    m[0] = (f32)arg0[0] * (1.0f / 4096.0f);
    m[1] = (f32)arg0[1] * (1.0f / 4096.0f);
    m[2] = (f32)arg0[2] * (1.0f / 4096.0f);
    m[3] = (f32)arg0[3] * (1.0f / 4096.0f);
    m[4] = (f32)arg0[4] * (1.0f / 4096.0f);
    m[5] = (f32)arg0[5] * (1.0f / 4096.0f);

    inv = 1.0f / sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);
    m[0] *= inv;
    arg1[0] = (s16)(m[0] * 4096.0f);
    m[1] *= inv;
    arg1[1] = (s16)(m[1] * 4096.0f);
    m[2] *= inv;
    arg1[2] = (s16)(m[2] * 4096.0f);

    inv = 1.0f / sqrtf(m[3] * m[3] + m[4] * m[4] + m[5] * m[5]);
    m[3] *= inv;
    m[4] *= inv;
    m[5] *= inv;

    m[6] = m[1] * m[5] - m[2] * m[4];
    m[7] = m[2] * m[3] - m[0] * m[5];
    m[8] = m[0] * m[4] - m[1] * m[3];

    inv = 1.0f / sqrtf(m[6] * m[6] + m[7] * m[7] + m[8] * m[8]);
    m[6] *= inv;
    arg1[6] = (s16)(m[6] * 4096.0f);
    m[7] *= inv;
    arg1[7] = (s16)(m[7] * 4096.0f);
    m[8] *= inv;
    arg1[8] = (s16)(m[8] * 4096.0f);

    arg1[3] = (s16)((m[2] * m[7] - m[1] * m[8]) * 4096.0f);
    arg1[4] = (s16)((m[0] * m[8] - m[2] * m[6]) * 4096.0f);
    arg1[5] = (s16)((m[1] * m[6] - m[0] * m[7]) * 4096.0f);
}
