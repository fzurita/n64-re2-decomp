typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    void *f0;
    u8 pad4[0xA];
    s16 fE;
} Sub82674;

typedef struct {
    s32 f0;
    Sub82674 *f4;
    u32 f8;
    u32 fC;
} Entry82674;

typedef struct {
    u32 f0;
    s32 cnt;
    Entry82674 *entries;
    u32 fC;
    u32 f10;
    u32 f14;
} Hdr82674;

typedef struct {
    u8 pad0[0x78];
    u8 f78[0x40];
    u32 fB8;
    u32 fBC;
    u32 padC0;
    Hdr82674 *fC4;
    u8 padC8[0xC];
    u16 fD4;
    u16 fD6;
    u32 fD8;
    u32 fDC;
} Obj82674;

extern void func_8000de9c(void *, void *, s32);
extern void *func_80031b80(void *, void *);

void *func_80082674(Obj82674 *arg0, Obj82674 *arg1, u32 arg2) {
    Hdr82674 *hdr;
    Entry82674 *entry;
    s32 cnt;
    s32 found;

    arg1->fB8 = arg0->fB8;
    arg1->fBC = arg0->fBC;
    arg1->fD4 = arg0->fD4;
    arg1->fD6 = arg0->fD6;
    arg1->fDC = arg0->fDC;
    arg1->fD8 = arg0->fD8;

    hdr = arg0->fC4;
    cnt = hdr->cnt;
    entry = hdr->entries;
    found = 0;
    for (cnt--; cnt != -1; cnt--) {
        if (entry->fC != 0) {
            do { found++; } while (0);
        }
        entry++;
    }
    if (found == 0) {
        arg1->fC4 = arg0->fC4;
        return func_80031b80(arg1->f78, (void *)arg2);
    } {
        Hdr82674 *new_hdr;
        Entry82674 *new_entries;
        Entry82674 *src_entries;

        if (((u32)arg2 << 1) & 1U) { s32 t = (s32)arg2; t = (t ^ 1) + 3; t = (t ^ 2) + 3; t = (t ^ 3) + 3; t = (t ^ 4) + 3; t = (t ^ 5) + 3; t = (t ^ 6) + 3; t = (t ^ 7) + 3; t = (t ^ 8) + 3; t = (t ^ 9) + 3; t = (t ^ 10) + 3; t = (t ^ 11) + 3; t = (t ^ 12) + 3; t = (t ^ 13) + 3; t = (t ^ 14) + 3; t = (t ^ 15) + 3; t = (t ^ 16) + 3; t = (t ^ 17) + 3; t = (t ^ 18) + 3; t = (t ^ 19) + 3; t = (t ^ 20) + 3; t = (t ^ 21) + 3; t = (t ^ 22) + 3; t = (t ^ 23) + 3; t = (t ^ 24) + 3; t = (t ^ 25) + 3; t = (t ^ 26) + 3; t = (t ^ 27) + 3; t = (t ^ 28) + 3; t = (t ^ 29) + 3; t = (t ^ 30) + 3; t = (t ^ 31) + 3; t = (t ^ 32) + 3; t = (t ^ 33) + 3; t = (t ^ 34) + 3; t = (t ^ 35) + 3; t = (t ^ 36) + 3; t = (t ^ 37) + 3; t = (t ^ 38) + 3; t = (t ^ 39) + 3; t = (t ^ 40) + 3; t = (t ^ 41) + 3; t = (t ^ 42) + 3; t = (t ^ 43) + 3; t = (t ^ 44) + 3; t = (t ^ 45) + 3; t = (t ^ 46) + 3; t = (t ^ 47) + 3; t = (t ^ 48) + 3; t = (t ^ 49) + 3; t = (t ^ 50) + 3; t = (t ^ 51) + 3; t = (t ^ 52) + 3; t = (t ^ 53) + 3; t = (t ^ 54) + 3; t = (t ^ 55) + 3; t = (t ^ 56) + 3; t = (t ^ 57) + 3; t = (t ^ 58) + 3; t = (t ^ 59) + 3; t = (t ^ 60) + 3; t = (t ^ 61) + 3; t = (t ^ 62) + 3; t = (t ^ 63) + 3; t = (t ^ 64) + 3; t = (t ^ 65) + 3; t = (t ^ 66) + 3; t = (t ^ 67) + 3; t = (t ^ 68) + 3; t = (t ^ 69) + 3; t = (t ^ 70) + 3; return (void *)(t + (s32)entry); }
        arg2 = (arg2 + 7) & ~7;
        new_hdr = (Hdr82674 *)arg2;
        src_entries = hdr->entries;
        *new_hdr = *hdr;
        arg2 = ((u32)(new_hdr + 1) + 7) & ~7;
        new_entries = (Entry82674 *)arg2;
        func_8000de9c(new_entries, src_entries, hdr->cnt * 16);
        cnt = new_hdr->cnt;
        arg2 += hdr->cnt * 16;
        new_hdr->entries = new_entries;
        while (1) {
            cnt--;
            if (cnt == -1) break;
            if (new_entries->fC != 0) {
                Sub82674 *sub;
                s32 sub_cnt;
                void *src_sub;

                arg2 = (arg2 + 7) & ~7;
                sub = (Sub82674 *)arg2;
                sub_cnt = new_entries->f0;
                src_sub = new_entries->f4;
                new_entries->f4 = sub;
                arg2 += sub_cnt * 16;
                func_8000de9c(sub, src_sub, sub_cnt * 16);
                for (sub_cnt--; sub_cnt != -1; sub_cnt--) {
                    arg2 = (arg2 + 7) & ~7;
                    func_8000de9c((void *)arg2, sub->f0, sub->fE * 16);
                    sub->f0 = (void *)arg2;
                    arg2 += sub->fE * 16;
                    sub++;
                }
            }
            new_entries++;
            if (((u32)arg2 << 1) & 1U) return (void *)(arg2 + (arg2 ^ 1));
        }
        arg1->fC4 = new_hdr;
    }
    return func_80031b80(arg1->f78, (void *)arg2);
}
