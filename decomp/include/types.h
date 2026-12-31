#ifndef RE2_BASE_TYPES_H
#define RE2_BASE_TYPES_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef enum { _RE2_PTR32_MAX = 0xFFFFFFFFU } Re2Ptr32; /* 4B unsigned guest VA handle: ILP32==LP64 size/align, zero-extends on LP64, distinct TBAA set on GCC 2.95.1 */
typedef enum { _RE2_PTR32B_MAX = 0xFFFFFFFFU } Re2Ptr32B; /* second distinct 4B guest VA handle alias set (for nested ptr-to-ptr TBAA) */
typedef enum { _RE2_S32L_MIN = -2147483647 - 1, _RE2_S32L_MAX = 2147483647 } Re2S32Long; /* 4B signed int (ILP32==LP64, distinct TBAA set for retail 'long' fields) */
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef unsigned char byte;
typedef signed char sbyte;
typedef unsigned short word;
typedef unsigned int dword;
typedef unsigned long long qword;
typedef long long longlong;
typedef unsigned long long ulonglong;

#ifndef NULL
#define NULL ((void *)0)
#endif

/* libultra PR/os_system.h TV type constants (osTvType) */
#ifndef OS_TV_PAL
#define OS_TV_PAL  0
#define OS_TV_NTSC 1
#define OS_TV_MPAL 2
#endif

/* LP64-safe 4-byte guest pointer-cell accessors.
 * On N64 MIPS (ILP32, sizeof(void*) == 4), these expand to native pointer-cell
 * operations preserving exact GCC 2.95.1 TBAA alias sets and POSTINCREMENT codegen.
 * On LP64 hosts (sizeof(void*) == 8), these read/write exactly 4 bytes (zero-extended
 * to 64-bit pointer) with zero adjacent-word corruption and zero strict-aliasing UB. */
#if defined(__mips__) || defined(_MIPS_SZPTR)
#define RE2_PTR(T, h)                    ((T *)(u32)(h))
#define RE2_PTR_ADDR(p)                  ((u32)(p))
#define RE2_PTR_AT(T, base, i)           ((T *)(u32)((u32 *)(u32)(base))[(i)])
#define RE2_PTR_CELL(T)                  T *
#define RE2_PTR_GET(cell, T)             ((T *)(cell))
#define RE2_PTR_SET(cell, T, v)          ((cell) = (v))
#define RE2_PTR_POSTINC(cell, T)         ((cell)++)
#define RE2_PTR_POSTDEC(cell, T)         ((cell)--)
#define RE2_PTR_ADD(cell, T, n)          ((cell) += (n))
#define RE2_PTR_FIELD_POSTINC(field, T)  ((*(T **)&(field))++)
#define RE2_PTR_POSTINC_ADDR(addr, T)    ((*(T **)(addr))++)
#define RE2_PTR_ADD_ADDR(addr, T, n)     ((*(T **)(addr)) += (n))
#define RE2_PTR_LOAD(addr, T)            (*(T **)(addr))
#define RE2_PTR_STORE(addr, T, v)        (*(T **)(addr) = (v))
#define RE2_PTR_IDX_LOAD(base, i, T)     (((T **)(base))[(i)])
#define RE2_PTR_IDX_STORE(base, i, T, v) (((T **)(base))[(i)] = (v))
#define RE2_FPTR_LOAD(addr, FnPtrT)      (*(FnPtrT *)(addr))
#define RE2_FPTR_CELL(FnPtrT)            FnPtrT
#define RE2_FPTR_GET(cell, FnPtrT)       (cell)
#define RE2_FPTR_SET(cell, FnPtrT, v)    ((cell) = (v))
#define RE2_U32_HI16(p)                  (((u16 *)(p))[0])
#define RE2_U32_LO16(p)                  (((u16 *)(p))[1])
#define RE2_BE_SUBWORD_U16(w_sym, lo_sym) (lo_sym)
#define RE2_U32_B0(p)                    (((u8 *)(p))[0])
#define RE2_U32_B1(p)                    (((u8 *)(p))[1])
#define RE2_U32_B2(p)                    (((u8 *)(p))[2])
#define RE2_U32_B3(p)                    (((u8 *)(p))[3])
#define RE2_U32_B3_MASK(p, m)            ((*(u32 *)(p)) & (m))
#define RE2_BE_U32_HI16_MASK(w, m16)     ((w) & ((u32)(m16) << 16))
#define RE2_BE_U32_HI16_CONST(v16)       ((u32)(v16) << 16)
#define RE2_BE_U32_HI16_CLEAR(val, m16)  ((val) & ~((u32)(m16) << 16))
#define RE2_BE_U32_HI16_AND_EQ(w, m16)   ((w) &= (((u32)(m16) << 16) | 0xFFFFU))
#define RE2_BE_U32_HI16_OR_EQ(w, v16)    ((w) |= ((u32)(v16) << 16))
#define RE2_BE_U32_B0_MASK(w, m8)        ((w) & ((u32)(m8) << 24))
#define RE2_BE_U32_B0_CONST(v8)          ((u32)(v8) << 24)
#define RE2_BE_BYTES32(v)                (v)
#define RE2_U16_HI8(p)                   (((u8 *)(p))[0])
#define RE2_U16_LO8(p)                   (((u8 *)(p))[1])
#define RE2_PACK_MAT_NVERTS(mat, nv)     (((u32)(mat) << 16) | ((u32)(nv) << 8))
#define RE2_PACK_MAT_ONLY(mat)           ((u32)(mat) << 16)
#define RE2_PACK_BE_U16_PAIR(hi, lo)     (((u32)(u16)(hi) << 16) | (u32)(u16)(lo))
#define RE2_COPY_TEX_HDR8(dst, src)      __builtin_memcpy((dst), (src), 8)
#define RE2_BE16(x)                      (x)
#define RE2_BE32(x)                      (x)
#define RE2_BE2(v)                       (v)
#define RE2_BE4(v)                       (v)
#define RE2_BE_HW_SWAP(v)                (v)
#define RE2_BE_PAIR(a, b)                a; b
#define RE2_BE_QUAD(a, b, c, d)          a; b; c; d
#define RE2_IF_BE(be_expr, le_expr)      (be_expr)
#define RE2_BE_XOR1(idx)                 ((idx) ^ 1)
#define RE2_BE_PTR_XOR3(p)               RE2_PTR(u8, RE2_PTR_ADDR(p) ^ 3)
#define RE2_BE_B1_SHIFT(v)               ((v) << 16)
#define RE2_LE_SWAP_XY32(v)              ((void)0)
#define RE2_LE_SWAP_XY_PAIR(a)           ((void)0)
#define RE2_LE_MIRROR_U16_HI(u)          ((void)0)
#define RE2_STICK_THRESH(held, bit, press, rel) (press)
#define RE2_TILE_CLAMP_W(load_w, exact_w) (load_w)
#define RE2_TILE_SLICE_H(max_h)          (max_h)
#define RE2_TILE_LOAD_H(tile_h, cur_y, total_h) (tile_h)
#define RE2_PORTRAIT_MERGE_PC(is_tofu, h1, h2) do {} while (0)
#define RE2_WORLDSNAP_POLL_TICK()        (0)
#define RE2_WORLDSNAP_HYDRATING()        (0)
#define RE2_WORLDSNAP_POST_INIT()        do {} while (0)
#define RE2_BG_FADE_SLOT_CLIP_PC(alt, cspr, zspr, td) do {} while (0)
#define RE2_BG_FADE_RESET_PC(cspr, zspr) do {} while (0)
#define RE2_BGMASK_SPAN_NEXT(cx, sx1)    ((cx)++ < (sx1))
#define RE2_BE_SET_SXY(sv_u, be_expr, x_val, y_val) ((sv_u).xy = (be_expr))
#define RE2_BE32_ARRAY_SWAP(ptr, n)      do {} while (0)
#define RE2_PHYS0_PTR(T, p)              ((T *)(p))
#define RE2_PHYS0_GUARD(T, var)          do {} while (0)
#define RE2_RET_ABI(narrowT, mipsT)      mipsT
#define RE2_SMP_MB()                     do {} while (0)
#define RE2_IDLE_FOREVER()               do { for (;;) {} } while (0)
#define RE2_RUNNING_THREAD()             (os_running_thread)
#else
static __inline__ void *_re2_ptr32_load(const void *addr) {
    u32 v;
    __builtin_memcpy(&v, addr, 4);
    return (void *)(unsigned long long)v;
}
static __inline__ void *_re2_ptr32_store(void *addr, const void *val) {
    u32 v = (u32)(unsigned long long)val;
    __builtin_memcpy(addr, &v, 4);
    return (void *)val;
}
static __inline__ void *_re2_ptr32_postinc(void *cell, u32 stride) {
    u32 old, nxt;
    __builtin_memcpy(&old, cell, 4);
    nxt = old + stride;
    __builtin_memcpy(cell, &nxt, 4);
    return (void *)(unsigned long long)old;
}
static __inline__ void *_re2_ptr32_add(void *cell, s32 delta) {
    u32 v;
    __builtin_memcpy(&v, cell, 4);
    v = (u32)((s32)v + delta);
    __builtin_memcpy(cell, &v, 4);
    return (void *)(unsigned long long)v;
}
#define _RE2_ADDR64(x)                   ((sizeof((0, (x))) == 4) ? (unsigned long long)(u32)(unsigned long long)(x) : (unsigned long long)(x))
#define RE2_PTR(T, h)                    ((T *)_RE2_ADDR64(h))
#define RE2_PTR_ADDR(p)                  ((u32)(unsigned long long)(p))
#define RE2_PTR_AT(T, base, i)           ((T *)(unsigned long long)((const u32 *)_RE2_ADDR64(base))[(i)])
#define RE2_PTR_CELL(T)                  Re2Ptr32
#define RE2_PTR_GET(cell, T)             ((T *)(unsigned long long)(u32)(cell))
#define RE2_PTR_SET(cell, T, v)          ((T *)(unsigned long long)((cell) = (Re2Ptr32)(u32)(unsigned long long)(v)))
#define RE2_PTR_POSTINC(cell, T)         ((T *)_re2_ptr32_postinc((void *)&(cell), (u32)sizeof(T)))
#define RE2_PTR_POSTDEC(cell, T)         ((T *)_re2_ptr32_postinc((void *)&(cell), (u32)(-(s32)sizeof(T))))
#define RE2_PTR_ADD(cell, T, n)          ((T *)_re2_ptr32_add((void *)&(cell), (s32)((n) * (s32)sizeof(T))))
#define RE2_PTR_FIELD_POSTINC(field, T)  ((T *)_re2_ptr32_postinc((void *)&(field), (u32)sizeof(T)))
#define RE2_PTR_POSTINC_ADDR(addr, T)    ((T *)_re2_ptr32_postinc((void *)_RE2_ADDR64(addr), (u32)sizeof(T)))
#define RE2_PTR_ADD_ADDR(addr, T, n)     ((T *)_re2_ptr32_add((void *)_RE2_ADDR64(addr), (s32)((n) * (s32)sizeof(T))))
#define RE2_PTR_LOAD(addr, T)            ((T *)_re2_ptr32_load((const void *)_RE2_ADDR64(addr)))
#define RE2_PTR_STORE(addr, T, v)        ((T *)_re2_ptr32_store((void *)_RE2_ADDR64(addr), (const void *)_RE2_ADDR64(v)))
#define RE2_PTR_IDX_LOAD(base, i, T)     ((T *)_re2_ptr32_load((const u8 *)_RE2_ADDR64(base) + (long long)(i) * 4LL))
#define RE2_PTR_IDX_STORE(base, i, T, v) ((T *)_re2_ptr32_store((u8 *)_RE2_ADDR64(base) + (long long)(i) * 4LL, (const void *)_RE2_ADDR64(v)))
#define RE2_FPTR_LOAD(addr, FnPtrT)      ((FnPtrT)(unsigned long long)_re2_ptr32_load((const void *)_RE2_ADDR64(addr)))
#define RE2_FPTR_CELL(FnPtrT)            Re2Ptr32
#define RE2_FPTR_GET(cell, FnPtrT)       ((FnPtrT)(unsigned long long)(u32)(cell))
#define RE2_FPTR_SET(cell, FnPtrT, v)    ((FnPtrT)(unsigned long long)((cell) = (Re2Ptr32)(u32)(unsigned long long)(v)))
#define RE2_U32_HI16(p)                  (((u16 *)(p))[1])
#define RE2_U32_LO16(p)                  (((u16 *)(p))[0])
#define RE2_BE_SUBWORD_U16(w_sym, lo_sym) RE2_U32_LO16(&(w_sym))
#define RE2_U32_B0(p)                    (((u8 *)(p))[3])
#define RE2_U32_B1(p)                    (((u8 *)(p))[2])
#define RE2_U32_B2(p)                    (((u8 *)(p))[1])
#define RE2_U32_B3(p)                    (((u8 *)(p))[0])
#define RE2_U32_B3_MASK(p, m)            (((u8 *)(p))[3] & (m))
#define RE2_BE_U32_HI16_MASK(w, m16)     ((u32)(w) & (u32)(u16)(m16))
#define RE2_BE_U32_HI16_CONST(v16)       ((u32)(u16)(v16))
#define RE2_BE_U32_HI16_CLEAR(val, m16)  ((u32)(val) & ~(u32)(u16)(m16))
#define RE2_BE_U32_HI16_AND_EQ(w, m16)   ((w) &= (0xFFFF0000U | (u32)(u16)(m16)))
#define RE2_BE_U32_HI16_OR_EQ(w, v16)    ((w) |= (u32)(u16)(v16))
#define RE2_BE_U32_B0_MASK(w, m8)        ((u32)(w) & (u32)(u8)(m8))
#define RE2_BE_U32_B0_CONST(v8)          ((u32)(u8)(v8))
#define RE2_BE_BYTES32(v)                ((((u32)(v) & 0xFFU) << 24) | (((u32)(v) & 0xFF00U) << 8) | (((u32)(v) & 0xFF0000U) >> 8) | (((u32)(v) >> 24) & 0xFFU))
#define RE2_U16_HI8(p)                   (((u8 *)(p))[1])
#define RE2_U16_LO8(p)                   (((u8 *)(p))[0])
#define RE2_PACK_MAT_NVERTS(mat, nv)     ((u32)(u16)(mat) | ((u32)(u8)(nv) << 16))
#define RE2_PACK_MAT_ONLY(mat)           ((u32)(u16)(mat))
#define RE2_PACK_BE_U16_PAIR(hi, lo)     (((u32)(u16)(lo) << 16) | (u32)(u16)(hi))
static __inline__ void _re2_copy_tex_hdr8(void *dst, const void *src) {
    u32 w0, w1;
    u16 h[2];
    __builtin_memcpy(&w0, (const u8 *)src + 0, 4);
    __builtin_memcpy(&w1, (const u8 *)src + 4, 4);
    h[0] = (u16)(w1 >> 16);
    h[1] = (u16)(w1 & 0xFFFFu);
    __builtin_memcpy((u8 *)dst + 0, &w0, 4);
    __builtin_memcpy((u8 *)dst + 4, h, 4);
}
#define RE2_COPY_TEX_HDR8(dst, src)      _re2_copy_tex_hdr8((dst), (src))
#define RE2_BE16(x)                      __builtin_bswap16((u16)(x))
#define RE2_BE32(x)                      __builtin_bswap32((u32)(x))
#define RE2_BE2(v)                       (__builtin_bswap16((u16)(v)))
#define RE2_BE4(v)                       (__builtin_bswap32((u32)(v)))
static __inline__ u32 _re2_swap_h16(u32 v) {
    return (v >> 16) | (v << 16);
}
#define RE2_BE_HW_SWAP(v)                _re2_swap_h16((u32)(v))
#define RE2_BE_PAIR(a, b)                b; a
#define RE2_BE_QUAD(a, b, c, d)          d; c; b; a
#define RE2_IF_BE(be_expr, le_expr)      (le_expr)
#define RE2_BE_XOR1(idx)                 (idx)
#define RE2_BE_PTR_XOR3(p)               (p)
#define RE2_BE_B1_SHIFT(v)               ((v) << 8)
#define RE2_LE_SWAP_XY32(v)              do { (v) = ((u32)(v) >> 16) | ((u32)(v) << 16); } while (0)
#define RE2_LE_SWAP_XY_PAIR(a)           do { s16 _re2_t = ((s16 *)(a))[0]; ((s16 *)(a))[0] = ((s16 *)(a))[1]; ((s16 *)(a))[1] = _re2_t; } while (0)
#define RE2_LE_MIRROR_U16_HI(u)          do { (u).w.h = (u).w.l; } while (0)
#define RE2_STICK_THRESH(held, bit, press, rel) (((held) & (bit)) ? (rel) : (press))
static __inline__ s32 _re2_tile_clamp_w(s32 load_w, s32 exact_w) {
    return (exact_w > 0 && exact_w < load_w) ? exact_w : load_w;
}
#define RE2_TILE_CLAMP_W(load_w, exact_w) _re2_tile_clamp_w((s32)(load_w), (s32)(exact_w))
#define RE2_TILE_SLICE_H(max_h)          (((max_h) > 1) ? ((max_h) - 1) : (max_h))
#define RE2_TILE_LOAD_H(tile_h, cur_y, total_h) (((cur_y) < (total_h)) ? ((tile_h) + 1) : (tile_h))
#define RE2_PORTRAIT_MERGE_PC(is_tofu, h1, h2) \
    do { if (is_tofu) { (h1) = 20; (h2) = 20; } else { (h1) = 40; (h2) = 0; } } while (0)
extern int  pc_worldsnap_poll_tick(void);
extern int  pc_worldsnap_is_hydrating(void);
extern void pc_worldsnap_on_session_ready(void);
#define RE2_WORLDSNAP_POLL_TICK()        pc_worldsnap_poll_tick()
#define RE2_WORLDSNAP_HYDRATING()        pc_worldsnap_is_hydrating()
#define RE2_WORLDSNAP_POST_INIT()        pc_worldsnap_on_session_ready()
/* PC-only prologue crossfade slide clipping: static 320x192 slides subtract
 * 24*320 (0x1E00) from img_addr to center vertically in a 240px S2DEX sprite,
 * causing S2DEX to overread into the slide's 512-byte TLUT and adjacent slide
 * buffers at rows 0..23 and 216..239. On PC, position the S2DEX sprite at
 * frame_y = y_pad and frame_h = image_h = tex_height instead. */
static __inline__ void _re2_bg_fade_slot_state(int reset, int slot, int set_slot,
                                               s16 *fy0, s16 *fh0, s16 *fy1, s16 *fh1) {
    static s16 s_fy[2] = { 0, 0 };
    static s16 s_fh[2] = { 240 << 2, 240 << 2 };
    if (reset) {
        s_fy[0] = 0; s_fy[1] = 0;
        s_fh[0] = (s16)(240 << 2); s_fh[1] = (s16)(240 << 2);
        return;
    }
    if (set_slot) {
        s_fy[slot] = (slot == 0) ? *fy0 : *fy1;
        s_fh[slot] = (slot == 0) ? *fh0 : *fh1;
    }
    *fy0 = s_fy[0]; *fh0 = s_fh[0];
    *fy1 = s_fy[1]; *fh1 = s_fh[1];
}
#define RE2_BG_FADE_SLOT_CLIP_PC(alt, cspr, zspr, td) \
    do { \
        int _slot = ((alt) != 0) ? 1 : 0; \
        s32 _h = (td)->height; \
        s32 _pitch = (td)->pitch; \
        s16 _fy = 0, _fh = (s16)(240 << 2); \
        if (_h > 0 && _h < 240 && _pitch > 0) { \
            s32 _ypad = (240 - _h) >> 1; \
            s32 _bias = _ypad * _pitch; \
            s32 _real_img = (td)->img_addr + _bias; \
            s32 _expect_tlut = (_real_img + _pitch * _h + 7) & ~7; \
            if (_expect_tlut == (td)->tlut_addr) { \
                _fy = (s16)(_ypad << 2); \
                _fh = (s16)(_h << 2); \
                if (_slot) { (zspr)->image_ptr = _real_img; } \
                else       { (cspr)->image_ptr = _real_img; } \
            } \
        } \
        { \
            s16 _fy0 = _fy, _fh0 = _fh, _fy1 = _fy, _fh1 = _fh; \
            _re2_bg_fade_slot_state(0, _slot, 1, &_fy0, &_fh0, &_fy1, &_fh1); \
            (cspr)->frame_y = _fy0; (cspr)->frame_h = _fh0; (cspr)->image_h = _fh0; \
            (zspr)->frame_y = _fy1; (zspr)->frame_h = _fh1; (zspr)->image_h = _fh1; \
        } \
    } while (0)
#define RE2_BG_FADE_RESET_PC(cspr, zspr) \
    do { \
        _re2_bg_fade_slot_state(1, 0, 0, NULL, NULL, NULL, NULL); \
        (cspr)->frame_y = 0; \
        (zspr)->frame_y = 0; \
    } while (0)
#define RE2_BGMASK_SPAN_NEXT(cx, sx1)    (++(cx) < (sx1))
#define RE2_BE_SET_SXY(sv_u, be_expr, x_val, y_val) do { (sv_u).s.x = (s16)(x_val); (sv_u).s.y = (s16)(y_val); } while (0)
static __inline__ void _re2_be32_array_swap(u32 *p, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        p[i] = __builtin_bswap32(p[i]);
    }
}
#define RE2_BE32_ARRAY_SWAP(ptr, n)      _re2_be32_array_swap((u32 *)(ptr), (u32)(n))
static __inline__ void *_re2_phys0_ptr(unsigned long long v) {
    return (void *)(v ? v : 0x80000000ULL);
}
#define RE2_PHYS0_PTR(T, p)              ((T *)_re2_phys0_ptr(_RE2_ADDR64(p)))
#define RE2_PHYS0_GUARD(T, var)          do { if ((var) == 0) (var) = RE2_PTR(T, 0x80000000u); } while (0)
#define RE2_RET_ABI(narrowT, mipsT)      narrowT
#define RE2_SMP_MB()                     __sync_synchronize()
extern void pc_hle_idle_forever(void);
#define RE2_IDLE_FOREVER()               pc_hle_idle_forever()
extern unsigned int pc_hle_running_thread(void);
#define RE2_RUNNING_THREAD()             pc_hle_running_thread()
#endif

#endif
