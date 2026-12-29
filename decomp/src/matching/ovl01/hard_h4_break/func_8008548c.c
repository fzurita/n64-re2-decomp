#include "types.h"
#include "re2_debug.h"

typedef struct Sub8548cA {
    s32 count;
    u8 *list0;
    u8 *list1;
} Sub8548cA;

typedef struct Obj8548c {
    s32 flags;
    u8 pad_04[0x64];
    u8 unk_68[0x44];
    s32 *unk_ac;
    u8 pad_b0[0x18];
    Sub8548cA *unk_c8;
    s32 unk_cc;
} Obj8548c;

typedef struct Arg1_8548c {
    u8 pad_00[0x48];
    s32 unk_48;
} Arg1_8548c;

typedef struct Bucket8548c {
    s32 key;
    s32 pad_04;
    struct Node8548c *head;
    s32 pad_0c;
} Bucket8548c;

typedef struct Node8548c {
    void *unk_00;
    struct Node8548c *next;
    Arg1_8548c *unk_08;
    void *unk_0c;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} Node8548c;

typedef struct Elem8548c {
    u8 pad_00[8];
    void *ptr_08;
    s16 unk_0c;
    s16 pad_0e;
} Elem8548c;

typedef struct Global8548c {
    u8 pad_00[8];
    s32 count;
    u8 pad_0c[0x18];
    Bucket8548c buckets[128];
} Global8548c;

extern Global8548c D_80124858;
extern Node8548c D_8012507c[];
extern s32 D_80124830;

void func_8008548c(Obj8548c *arg0, Arg1_8548c *arg1, s32 arg2) {
    Global8548c *g = &D_80124858;
    Sub8548cA *sub = arg0->unk_c8;
    s32 count = sub->count;
    Elem8548c *elem;
    Bucket8548c *bucket;
    Node8548c *node;

    if ((arg0->flags & 8) && (sub->list1 != NULL) && (arg1->unk_48 != 0)) {
        elem = (Elem8548c *)sub->list1;
    } else {
        elem = (Elem8548c *)arg0->unk_c8->list0;
    }
    while (1) {
        s32 idx;
        if (--count == -1) {
            break;
        }
        idx = *(s32 *)((u8 *)elem->ptr_08 + 8);
        bucket = &g->buckets[0];
        if (idx >= 0) {
            s32 *tbl = arg0->unk_ac;
            if (tbl != NULL) {
                s32 key = tbl[idx];
                s32 off = ((key & 0x7F) * 0x10) + 0x24;
                bucket = (Bucket8548c *)((u8 *)g + off);
                if (key != bucket->key) {
                    RE2_BREAK0();
                }
            }
        }
        node = &D_8012507c[g->count++];
        node->next = bucket->head;
        bucket->head = node;
        node->unk_00 = elem;
        node->unk_08 = arg1;
        node->unk_0c = arg0->unk_68;
        if ((arg0->flags & 8) && (arg0->unk_c8->list1 != NULL) && (arg1->unk_48 != 0)) {
            node->unk_10 = arg1->unk_48 + (elem->unk_0c * 0x10);
        } else {
            node->unk_10 = 0;
        }
        if ((u32)(arg0->unk_cc - 1) < 0xFFFFFFFEU) {
            node->unk_14 = D_80124830 | 0x10;
        } else {
            node->unk_14 = D_80124830;
        }
        node->unk_18 = arg2;
        elem++;
    }
}
