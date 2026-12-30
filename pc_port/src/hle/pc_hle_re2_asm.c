/* pc_hle_re2_asm.c — Exact host C implementations of RE2 N64's hand-written
 * MIPS assembly routines:
 *   - 9 PSX GTE Q12 fixed-point matrix/vector functions (0x80041fe0..0x80042824)
 *     verified instruction-by-instruction against decomp/build/elf/ovl01.elf
 *     (all outputs buffered in temporaries for in-place pointer aliasing safety!)
 *   - 3 Factor 5 GSM 06.10 speech DSP routines (0x800b62c0..0x800b68c0)
 *     verified bit-exact across IJIM/BFN/RS64
 *   - Boot CP0/idle helpers (boot_set_cp0_sr_asm, boot_init_fpu_asm)
 */
#include "pc_guestmem.h"
#include "pc_hle.h"

#include <stdint.h>
#include <string.h>

static inline void *re2_ptr(const void *p)
{
#if UINTPTR_MAX > UINT32_MAX
    uintptr_t v = (uintptr_t)p;
    if ((v & 0xFFFFFFFF00000000ULL) == 0xFFFFFFFF00000000ULL)
        return (void *)(uintptr_t)(uint32_t)v;
#endif
    return (void *)p;
}

static inline int16_t re2_s16(const void *p, size_t off)
{
    int16_t v;
    memcpy(&v, (const uint8_t *)p + off, 2);
    return v;
}

static inline void re2_put_s16(void *p, size_t off, int16_t v)
{
    memcpy((uint8_t *)p + off, &v, 2);
}

/* =========================================================================
 * Boot CP0 & Idle ASM helpers (0x800004f0..0x80000518)
 * ========================================================================= */
extern void pc_hle_idle_forever(void);

void boot_set_cp0_sr_asm(int32_t watch_val)
{
    (void)watch_val;
}

void boot_init_fpu_asm(void)
{
    /* Retail 0x80000518 is literally an infinite spin loop entered by the
     * prio-0 init/idle thread after spawning all game/scheduler threads! */
    pc_hle_idle_forever();
}

/* =========================================================================
 * 9 PSX GTE Q12 Matrix / Vector MIPS-III ASM Functions
 *
 * MATRIX layout (32 bytes):
 *   +0x00: s16 m[3][3]  (18 bytes, row-major Q12: 4096 == 1.0)
 *   +0x12: s16 pad
 *   +0x14: s32 t[3]     (12 bytes)
 * SVECTOR layout (8 bytes): s16 vx, vy, vz, pad
 * VECTOR  layout (16 bytes): s32 vx, vy, vz, pad
 * ========================================================================= */

typedef struct {
    int16_t m[3][3];
    int16_t pad;
    int32_t t[3];
} Re2GteMatrix;

typedef struct {
    int16_t vx, vy, vz;
} Re2GteSVector;

typedef struct {
    int32_t vx, vy, vz;
} Re2GteVector;

/* 0x80041fe0: gte_mul_matrix_asm(m0, m1) -> m0->m = (m0->m * m1->m) >> 12, returns m0 */
void *gte_mul_matrix_asm(void *m0_v, const void *m1_v)
{
    Re2GteMatrix *m0 = (Re2GteMatrix *)re2_ptr(m0_v);
    const Re2GteMatrix *m1 = (const Re2GteMatrix *)re2_ptr(m1_v);
    int16_t a[3][3], b[3][3], out[3][3];
    memcpy(a, m0->m, sizeof(a));
    memcpy(b, m1->m, sizeof(b));
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            int32_t s = (int32_t)a[r][0] * (int32_t)b[0][c]
                      + (int32_t)a[r][1] * (int32_t)b[1][c]
                      + (int32_t)a[r][2] * (int32_t)b[2][c];
            out[r][c] = (int16_t)(s >> 12);
        }
    }
    memcpy(m0->m, out, sizeof(out));
    return m0;
}

/* 0x800421b4: gte_apply_matrix_lv_asm(m, v0, v1) -> v1 = (m->m * v0) >> 12 (64-bit dmult), returns v1 */
void *gte_apply_matrix_lv_asm(const void *m_v, const void *v0_v, void *v1_v)
{
    const Re2GteMatrix *m = (const Re2GteMatrix *)re2_ptr(m_v);
    const Re2GteVector *v0 = (const Re2GteVector *)re2_ptr(v0_v);
    Re2GteVector *v1 = (Re2GteVector *)re2_ptr(v1_v);
    int64_t x = v0->vx, y = v0->vy, z = v0->vz;
    int32_t ox = (int32_t)(((int64_t)m->m[0][0] * x + (int64_t)m->m[0][1] * y + (int64_t)m->m[0][2] * z) >> 12);
    int32_t oy = (int32_t)(((int64_t)m->m[1][0] * x + (int64_t)m->m[1][1] * y + (int64_t)m->m[1][2] * z) >> 12);
    int32_t oz = (int32_t)(((int64_t)m->m[2][0] * x + (int64_t)m->m[2][1] * y + (int64_t)m->m[2][2] * z) >> 12);
    v1->vx = ox;
    v1->vy = oy;
    v1->vz = oz;
    return v1;
}

/* 0x8004226c: gte_mul_matrix0_asm(m0, m1, m2) -> m2->m = (m0->m * m1->m) >> 12, returns m2 */
void *gte_mul_matrix0_asm(const void *m0_v, const void *m1_v, void *m2_v)
{
    const Re2GteMatrix *m0 = (const Re2GteMatrix *)re2_ptr(m0_v);
    const Re2GteMatrix *m1 = (const Re2GteMatrix *)re2_ptr(m1_v);
    Re2GteMatrix *m2 = (Re2GteMatrix *)re2_ptr(m2_v);
    int16_t a[3][3], b[3][3], out[3][3];
    memcpy(a, m0->m, sizeof(a));
    memcpy(b, m1->m, sizeof(b));
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            int32_t s = (int32_t)a[r][0] * (int32_t)b[0][c]
                      + (int32_t)a[r][1] * (int32_t)b[1][c]
                      + (int32_t)a[r][2] * (int32_t)b[2][c];
            out[r][c] = (int16_t)(s >> 12);
        }
    }
    memcpy(m2->m, out, sizeof(out));
    return m2;
}

/* 0x80042454: gte_mul_matrix2_asm(src, dst) — verified disassembly: 32-byte MATRIX copy, returns dst */
void *gte_mul_matrix2_asm(const void *src_v, void *dst_v)
{
    void *dst = re2_ptr(dst_v);
    memmove(dst, re2_ptr(src_v), 32);
    return dst;
}

/* 0x8004249c: 12-byte translation copy (dead code in retail, provided for completeness) */
void *func_8004249c(const void *src_v, void *dst_v)
{
    const uint8_t *src = (const uint8_t *)re2_ptr(src_v);
    uint8_t *dst = (uint8_t *)re2_ptr(dst_v);
    memmove(dst + 20, src + 20, 12);
    return dst;
}

/* 0x800424bc: gte_transpose_matrix_asm(src, dst) — verified disassembly: 20-byte CopyRotMatrix, returns dst */
void *gte_transpose_matrix_asm(const void *src_v, void *dst_v)
{
    void *dst = re2_ptr(dst_v);
    memmove(dst, re2_ptr(src_v), 20);
    return dst;
}

/* 0x800424ec: gte_comp_matrix_asm(m0, m1, m2) — full PSX CompMatrix, returns m2 */
void *gte_comp_matrix_asm(const void *m0_v, const void *m1_v, void *m2_v)
{
    const Re2GteMatrix *m0 = (const Re2GteMatrix *)re2_ptr(m0_v);
    const Re2GteMatrix *m1 = (const Re2GteMatrix *)re2_ptr(m1_v);
    Re2GteMatrix *m2 = (Re2GteMatrix *)re2_ptr(m2_v);
    int16_t a[3][3], b[3][3], out_m[3][3];
    int32_t t0[3], t1[3], out_t[3];
    memcpy(a, m0->m, sizeof(a));
    memcpy(b, m1->m, sizeof(b));
    memcpy(t0, m0->t, sizeof(t0));
    memcpy(t1, m1->t, sizeof(t1));
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            int32_t s = (int32_t)a[r][0] * (int32_t)b[0][c]
                      + (int32_t)a[r][1] * (int32_t)b[1][c]
                      + (int32_t)a[r][2] * (int32_t)b[2][c];
            out_m[r][c] = (int16_t)(s >> 12);
        }
        int64_t ts = (int64_t)a[r][0] * (int64_t)t1[0]
                   + (int64_t)a[r][1] * (int64_t)t1[1]
                   + (int64_t)a[r][2] * (int64_t)t1[2];
        out_t[r] = t0[r] + (int32_t)(ts >> 12);
    }
    memcpy(m2->m, out_m, sizeof(out_m));
    memcpy(m2->t, out_t, sizeof(out_t));
    return m2;
}

/* 0x8004276c: gte_apply_matrix_sv_asm(m, v0, v1) -> v1 (s16[3]) = (m->m * v0 (s16[3])) >> 12, returns v1 */
void *gte_apply_matrix_sv_asm(const void *m_v, const void *v0_v, void *v1_v)
{
    const Re2GteMatrix *m = (const Re2GteMatrix *)re2_ptr(m_v);
    const Re2GteSVector *v0 = (const Re2GteSVector *)re2_ptr(v0_v);
    Re2GteSVector *v1 = (Re2GteSVector *)re2_ptr(v1_v);
    int64_t x = v0->vx, y = v0->vy, z = v0->vz;
    int16_t ox = (int16_t)(((int64_t)m->m[0][0] * x + (int64_t)m->m[0][1] * y + (int64_t)m->m[0][2] * z) >> 12);
    int16_t oy = (int16_t)(((int64_t)m->m[1][0] * x + (int64_t)m->m[1][1] * y + (int64_t)m->m[1][2] * z) >> 12);
    int16_t oz = (int16_t)(((int64_t)m->m[2][0] * x + (int64_t)m->m[2][1] * y + (int64_t)m->m[2][2] * z) >> 12);
    v1->vx = ox;
    v1->vy = oy;
    v1->vz = oz;
    return v1;
}

/* 0x80042824: gte_apply_matrix_asm(m, v0, v1) -> v1 (s32[3]) = (m->m * v0 (s16[3])) >> 12, returns v1 */
void *gte_apply_matrix_asm(const void *m_v, const void *v0_v, void *v1_v)
{
    const Re2GteMatrix *m = (const Re2GteMatrix *)re2_ptr(m_v);
    const Re2GteSVector *v0 = (const Re2GteSVector *)re2_ptr(v0_v);
    Re2GteVector *v1 = (Re2GteVector *)re2_ptr(v1_v);
    int64_t x = v0->vx, y = v0->vy, z = v0->vz;
    int32_t ox = (int32_t)(((int64_t)m->m[0][0] * x + (int64_t)m->m[0][1] * y + (int64_t)m->m[0][2] * z) >> 12);
    int32_t oy = (int32_t)(((int64_t)m->m[1][0] * x + (int64_t)m->m[1][1] * y + (int64_t)m->m[1][2] * z) >> 12);
    int32_t oz = (int32_t)(((int64_t)m->m[2][0] * x + (int64_t)m->m[2][1] * y + (int64_t)m->m[2][2] * z) >> 12);
    v1->vx = ox;
    v1->vy = oy;
    v1->vz = oz;
    return v1;
}

/* =========================================================================
 * 3 Factor 5 GSM 06.10 Decoder DSP Tails (0x800b62c0..0x800b68c0)
 * Identical to IJIM/BFN/RS64 (verified bit-exact across 40/40 frames).
 * ========================================================================= */

static int32_t re2_gsm_mulhi15(int32_t a, int32_t b)
{
    uint32_t p = (uint32_t)a * (uint32_t)b;
    return (int32_t)(p + 0x4000u) >> 15;
}

void Gsm_RPE_Decoding(int16_t xmaxc, int16_t Mc, int16_t *xMcr, void *erpv)
{
    static const int8_t wt[8] = {
        (int8_t)0xc7, (int8_t)0xd7, (int8_t)0xe3, (int8_t)0xe7,
        (int8_t)0xf1, (int8_t)0xf3, (int8_t)0xf5, (int8_t)0xf7
    };
    int32_t shift, w9, coef, i;
    int16_t *erp = (int16_t *)re2_ptr(erpv);
    xMcr = (int16_t *)re2_ptr(xMcr);
    if ((int32_t)xmaxc - 7 > 0) {
        shift = ((int32_t)xmaxc - 8) >> 3;
        w9 = (int32_t)xmaxc & 7;
    } else {
        int32_t t = (xmaxc >= 0 && xmaxc <= 7) ? wt[xmaxc] : wt[0];
        shift = t >> 4;
        w9 = t & 7;
    }
    coef = (w9 << 11) + 0x47FF;
    {
        int32_t sh10 = 6 - shift;
        uint32_t round1 = 1u << ((uint32_t)(sh10 - 1) & 31u);
        for (i = 0; i < 13; i++) {
            int32_t v = (int32_t)xMcr[i];
            v = (int32_t)(((uint32_t)v << 13) - 0x7000u);
            v = re2_gsm_mulhi15(v, coef);
            v = (int32_t)((uint32_t)v + round1);
            v >>= (sh10 & 31);
            xMcr[i] = (int16_t)v;
        }
    }
    for (i = 0; i < 40; i++) erp[i] = 0;
    for (i = 0; i < 13; i++) erp[Mc + 3 * i] = xMcr[i];
}

void Gsm_Long_Term_Synthesis_Filtering(void *Sv, int16_t Ncr, int16_t bcr, void *erpv)
{
    static const uint16_t gain_tab[4] = {0x0ccd, 0x2ccd, 0x5333, 0x7fff};
    uint8_t *S = (uint8_t *)re2_ptr(Sv);
    int16_t *erp = (int16_t *)re2_ptr(erpv);
    int32_t k = re2_s16(S, 0x166);
    int32_t gain, i;
    if (Ncr >= 0x28 && Ncr <= 0x78)
        k = Ncr;
    re2_put_s16(S, 0x166, (int16_t)k);
    gain = (bcr >= 0 && bcr < 4) ? gain_tab[bcr] : gain_tab[0];
    for (i = 0; i < 120; i++) {
        uint16_t v;
        memcpy(&v, S + 0x50 + (size_t)i * 2u, 2);
        memcpy(S + (size_t)i * 2u, &v, 2);
    }
    for (i = 0; i < 40; i++) {
        int32_t idx = 120 - k + i;
        int32_t v = re2_gsm_mulhi15(re2_s16(S, (unsigned)idx * 2u), gain);
        v += erp[i];
        re2_put_s16(S, 0xF0u + (unsigned)i * 2u, (int16_t)v);
    }
}

static uint16_t re2_gsm_clip(int32_t x)
{
    int32_t neg = 0, t, y;
    if (x < 0) { neg = 1; x = -x; }
    if (x < 0x2B33) t = x << 1;
    else if (x < 0x4E66) t = x + 0x2B33;
    else t = (x >> 2) + 0x6600;
    y = (t - 0x7FFF <= 0) ? t : 0x7FFF;
    if (neg) y = -y;
    return (uint16_t)y;
}

static uint16_t re2_gsm_variant(int sf, int32_t a, int32_t b)
{
    switch (sf) {
    case 0: a >>= 2; b >>= 1; a += b; b >>= 1; a += b; break;
    case 1: a >>= 1; b >>= 1; a += b; break;
    case 2: a >>= 1; b >>= 2; b += a; a >>= 1; a += b; break;
    default: break;
    }
    return re2_gsm_clip(a);
}

void Short_term_synthesis_filtering(void *Sv, int32_t srcWord, int32_t dstWord)
{
    static const unsigned off_bytes[4] = {0x00, 0x1A, 0x36, 0x50};
    static const int32_t cnt_m11[4] = {0xC, 0xD, 0xC, 0x77};
    uint8_t *S = (uint8_t *)re2_ptr(Sv);
    int16_t *src = (int16_t *)(uintptr_t)(uint32_t)srcWord;
    int16_t *dst = (int16_t *)(uintptr_t)(uint32_t)dstWord;
    int32_t st[8];
    int32_t nrp7 = re2_s16(S, 0x164);
    for (int sf = 0; sf < 8; sf++)
        memcpy(&st[sf], S + 0x140 + (size_t)sf * 4u, 4);
    for (int sf = 0; sf < 4; sf++) {
        const uint8_t *arrA = S + 0x168, *arrB = S + 0x178;
        int32_t c[8];
        if (re2_s16(S, 0x188) != 0) {
            const uint8_t *tmp = arrA; arrA = arrB; arrB = tmp;
        }
        for (int i = 0; i < 8; i++)
            c[i] = (int16_t)re2_gsm_variant(sf, re2_s16(arrA, (unsigned)i * 2u), re2_s16(arrB, (unsigned)i * 2u));
        int32_t nrep = cnt_m11[sf] + 1;
        int16_t *sp = src + off_bytes[sf] / 2u;
        int16_t *dp = dst + off_bytes[sf] / 2u;
        for (int32_t si = 0; si < nrep; si++) {
            int32_t x = *sp++;
            for (int ti = 7; ti >= 0; ti--) {
                int32_t t = c[ti];
                x -= re2_gsm_mulhi15(st[ti], t);
                if (ti < 7)
                    st[ti + 1] = re2_gsm_mulhi15(t, x) + st[ti];
            }
            st[0] = x;
            nrp7 = x + re2_gsm_mulhi15(0x6E14, nrp7);
            int32_t scaled = (int32_t)((uint32_t)nrp7 << 1);
            int32_t tt = ((scaled >> 15) + 1) >> 1;
            int32_t outv = (tt == 0) ? (scaled & 0xFFF8)
                         : (tt < 0)  ? ((-32768) & 0xFFF8)
                                     : (0x7FFF & 0xFFF8);
            *dp++ = (int16_t)outv;
        }
    }
    for (int sf = 0; sf < 8; sf++)
        memcpy(S + 0x140 + (size_t)sf * 4u, &st[sf], 4);
    re2_put_s16(S, 0x164, (int16_t)nrp7);
}

/* Additional libultra cache / TLB / FPU stubs not defined in pc_hle_os.c */
void osWritebackDCacheAll(void) {}
void osUnmapTLBAll(void) {}
uint32_t __osGetFpcCsr(void) { return pc_hle_fcr31_peek(); }

/* 0x800b3640: speech_player_assign_id(u32 slot) — allocates next unused speech ID */
extern uint8_t  g_speechSlots[];
extern uint32_t g_speechNextId;

uint32_t speech_player_assign_id(uint32_t slot)
{
    for (;;) {
        uint32_t cand = g_speechNextId;
        uint32_t i;
        for (i = 0; i < 2; i++) {
            uint8_t st = g_speechSlots[i * 0x1228u + 0x1200u];
            if (st == 0 || i == slot)
                continue;
            uint32_t cur_id;
            memcpy(&cur_id, g_speechSlots + i * 0x1228u + 0x1224u, 4);
            if (cur_id == cand)
                break;
        }
        if (i == 2)
            break;
        uint32_t nxt = g_speechNextId + 1u;
        g_speechNextId = (nxt == 0xFFFFFFFFu) ? 0u : nxt;
    }
    uint32_t id = g_speechNextId;
    memcpy(g_speechSlots + slot * 0x1228u + 0x1224u, &id, 4);
    uint32_t nxt = id + 1u;
    g_speechNextId = (nxt == 0xFFFFFFFFu) ? 0u : nxt;
    return id;
}

extern void pc_hle_token_yield_for_event(void);
void pc_hle_spin_yield(void) { pc_hle_token_yield_for_event(); }
