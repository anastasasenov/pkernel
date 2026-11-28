/** pkernel : pt */

#pragma once

#include <stdint.h>

/* coroutine execution states */
#define PT_WAITING 0u
#define PT_YIELDED 1u
#define PT_EXITED  2u
#define PT_ENDED   3u

/* protothread structure */
struct pt_s {
    uint16_t lc;
};

#define PT_INIT(pt)   do { (pt)->lc = 0u; } while (0)

#define PT_BEGIN(pt)                                        \
    {                                                       \
        uint8_t pt_yield_flag = 1u;                         \
        (void)pt_yield_flag;                                \
        switch ((pt)->lc) {                                 \
        case 0:

/** @obsolete
#define PT_WAIT_UNTIL(pt, condition)                        \
    do {                                                    \
        (pt)->lc = (uint16_t)__LINE__;                      \
        case __LINE__:                                      \
        if (!(condition)) {                                 \
            return PT_WAITING;                              \
        }                                                   \
    } while (0)

#define PT_WAIT_WHILE(pt, condition) PT_WAIT_UNTIL((pt), !(condition))

#define PT_YIELD(pt)                                        \
    do {                                                    \
        pt_yield_flag = 0u;                                 \
        (pt)->lc = (uint16_t)__LINE__;                      \
        case __LINE__:                                      \
        if (pt_yield_flag == 0u) {                          \
            return PT_YIELDED;                              \
        }                                                   \
    } while (0)
*/

#define PT_EXIT(pt)                                         \
    do {                                                    \
        PT_INIT(pt);                                        \
        return PT_EXITED;                                   \
    } while (0)

#define PT_END(pt)                                          \
        }                                                   \
        PT_INIT(pt);                                        \
        return PT_ENDED;                                    \
    }

#define PT_WAIT_UNTIL(pt, condition)                        \
    do {                                                    \
        (pt)->lc = (uint16_t)__LINE__;                      \
        /* fall through */                                  \
        case __LINE__:                                      \
        if (!(condition)) {                                 \
            return PT_WAITING;                              \
        }                                                   \
    } while (0)

#define PT_WAIT_WHILE(pt, condition) PT_WAIT_UNTIL((pt), !(condition))

#define PT_YIELD(pt)                                        \
    do {                                                    \
        pt_yield_flag = 0u;                                 \
        (pt)->lc = (uint16_t)__LINE__;                      \
        /* fall through */                                  \
        case __LINE__:                                      \
        if (pt_yield_flag == 0u) {                          \
            return PT_YIELDED;                              \
        }                                                   \
    } while (0)
