/* libultra: src/os/createmesgqueue.c (osCreateMesgQueue) */

#include "types.h"

typedef struct {
    F5Ptr32 mtqueue;
    F5Ptr32 fullqueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    F5Ptr32 msg;
} MsgQ;

extern s32 msgq_ptr_slot;
void osCreateMesgQueue(MsgQ *mq, void *msg, s32 count) {
    mq->mtqueue = (F5Ptr32)(u32)&msgq_ptr_slot;
    mq->fullqueue = (F5Ptr32)(u32)&msgq_ptr_slot;
    mq->validCount = 0;
    mq->first = 0;
    mq->msgCount = count;
    mq->msg = (F5Ptr32)(u32)msg;
}
