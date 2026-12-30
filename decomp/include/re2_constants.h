#ifndef RE2_CONSTANTS_H
#define RE2_CONSTANTS_H

/*
 * Common sentinel values, RE2 fixed-point angles & scale units, actor/routine
 * packing helpers, bitmasks, N64 screen/buffer sizes, and IEEE-754 float
 * constants for Resident Evil 2 (USA, Rev A, N64).
 */

/* Common invalid-index / invalid-handle sentinels & index masks */
#define INVALID_IDX_U8      0xFF
#define INVALID_IDX_U16     0xFFFF
#define INVALID_IDX_U16_U   0xFFFFU
#define INVALID_HANDLE_U32  0xFFFFFFFFU
#define MASK_14BIT          0x3FFF

/* Standard integer bitmasks & sign bits */
#define BIT_MASK_4          0x0F
#define BIT_MASK_5          0x1F
#define BIT_MASK_6          0x3F
#define BIT_MASK_7          0x7F
#define BYTE_MASK           0xFF
#define BYTE_MASK_U         0xFFU
#define HALFWORD_MASK       0xFFFF
#define HALFWORD_MASK_U     0xFFFFU
#define S8_SIGN_BIT         0x80
#define S16_SIGN_BIT        0x8000
#define S16_MAX_VAL         0x7FFF
#define S32_SIGN_BIT        0x80000000
#define S32_SIGN_BIT_U      0x80000000U
#define S32_MAX_VAL         0x7FFFFFFF

/* RE2 / PS1 GTE 12-bit fixed-point angles (4096 units = 360 deg) */
#define ANGLE_360           0x1000
#define ANGLE_270           0x0C00
#define ANGLE_180           0x0800
#define ANGLE_135           0x0600
#define ANGLE_90            0x0400
#define ANGLE_45            0x0200
#define ANGLE_22_5          0x0100
#define ANGLE_11_25         0x0080
#define ANGLE_MASK          0x0FFF

/* RE2 / PS1 GTE 1.3.12 fixed-point unit scale (4096 = 1.0) */
#define FX_ONE              0x1000
#define FX_HALF             0x0800
#define FX_QUARTER          0x0400
#define FX_EIGHTH           0x0200
#define FX_SHIFT            12

/* Packed 4-byte actor routine state word (routine_0..3) */
#if !defined(__mips__) && !defined(_MIPS_SZPTR)
#ifndef RE2_BE4
#define RE2_BE4(w) (__builtin_bswap32((u32)(w)))
#endif
#ifndef RE2_BE2
#define RE2_BE2(h) (__builtin_bswap16((u16)(h)))
#endif
#define RE2_ROUTINE_PACK(r0, r1, r2, r3) \
    ((((u32)(r0)) & 0xFFU) | ((((u32)(r1)) & 0xFFU) << 8) | \
     ((((u32)(r2)) & 0xFFU) << 16) | ((((u32)(r3)) & 0xFFU) << 24))
#define RE2_ROUTINE_PACK_S32(r0, r1, r2, r3) \
    ((s32)RE2_ROUTINE_PACK((r0), (r1), (r2), (r3)))

#define RE2_RTN_INIT_0      0x00000000
#define RE2_RTN_MOVE_0      0x00000001
#define RE2_RTN_MOVE_1      0x00000101
#define RE2_RTN_MOVE_2      0x00000201
#define RE2_RTN_DAMAGE_0    0x00000002
#define RE2_RTN_DEAD_0      0x00000003
#else
#ifndef RE2_BE4
#define RE2_BE4(w) (w)
#endif
#ifndef RE2_BE2
#define RE2_BE2(h) (h)
#endif
#define RE2_ROUTINE_PACK(r0, r1, r2, r3) \
    ((((u32)(r0)) << 24) | (((u32)(r1)) << 16) | (((u32)(r2)) << 8) | ((u32)(r3)))
#define RE2_ROUTINE_PACK_S32(r0, r1, r2, r3) \
    ((s32)((((r0) & 0xFF) << 24) | (((r1) & 0xFF) << 16) | (((r2) & 0xFF) << 8) | ((r3) & 0xFF)))

#define RE2_RTN_INIT_0      0x00000000
#define RE2_RTN_MOVE_0      0x01000000
#define RE2_RTN_MOVE_1      0x01010000
#define RE2_RTN_MOVE_2      0x01020000
#define RE2_RTN_DAMAGE_0    0x02000000
#define RE2_RTN_DEAD_0      0x03000000
#endif

/* Common RE2 actor be_flag bits */
#define BE_FLAG_ALIVE       0x00000001
#define BE_FLAG_VISIBLE     0x00000002
#define BE_FLAG_COLLIDE     0x00000004
#define BE_FLAG_DAMAGEABLE  0x00000008
#define BE_FLAG_INVINCIBLE  0x00000010
#define BE_FLAG_NO_SHADOW   0x00000020
#define BE_FLAG_FLOOR_SNAP  0x00000040
#define BE_FLAG_HIT_LOCK    0x00000080
#define BE_FLAG_ACTIVE      0x80000000
#define BE_FLAG_ACTIVE_U    0x80000000U

/* Video, timing, and z104 streaming constants */
#define RE2_SCREEN_WIDTH    320
#define RE2_SCREEN_HEIGHT   240
#define RE2_FPS             30
#define ZLIB_IN_BUF_SIZE       0x8000
#define ZLIB_ZSTREAM_SIZE   0x38

/* Exact IEEE-754 single-precision math & trigonometry constants */
#define PI_F                3.1415927f
#define TWO_PI_F            6.2831855f
#define HALF_PI_F           1.5707964f
#define DEG2RAD_F           0.017453292f
#define RAD2DEG_F           57.29578f
#define SQRT2_F             1.414213562f
#define INV_SQRT2_F         0.70710677f

/* Exact IEEE-754 single-precision fixed-point reciprocal scale factors */
#define FX_INV_128          0.0078125f       /* 1 / 128   (2^-7)  */
#define FX_INV_256          0.00390625f      /* 1 / 256   (2^-8)  */
#define FX_INV_4096         0.00024414062f   /* 1 / 4096  (2^-12) */
#define FX_INV_32768        0.000030517578f  /* 1 / 32768 (2^-15) */

#endif /* RE2_CONSTANTS_H */
