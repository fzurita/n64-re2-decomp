/* libultra: src/os/createmesgqueue.c (osCreateMesgQueue) */

#include "types.h"

typedef struct {
    Re2Ptr32 mtqueue;
    Re2Ptr32 fullqueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    Re2Ptr32 msg;
} MsgQ;

extern s32 msgq_ptr_slot;
void osCreateMesgQueue(MsgQ *mq, void *msg, s32 count) {
    mq->mtqueue = (Re2Ptr32)(u32)&msgq_ptr_slot;
    mq->fullqueue = (Re2Ptr32)(u32)&msgq_ptr_slot;
    mq->validCount = 0;
    mq->first = 0;
    mq->msgCount = count;
    mq->msg = (Re2Ptr32)(u32)msg;
}
