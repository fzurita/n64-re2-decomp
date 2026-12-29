#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define _FINALROM
#include "PR/os_internal.h"
#include "PRinternal/viint.h"
#include "PRinternal/osint.h"

void __osTimerServicesInit(void) {
    __osCurrentTime = 0;
    __osBaseCounter = 0;
    __osViIntrCount = 0;
    __osTimerList->next = __osTimerList->prev = __osTimerList;
    __osTimerList->interval = __osTimerList->value = 0;
    __osTimerList->mq = NULL;
    __osTimerList->msg = 0;
}
