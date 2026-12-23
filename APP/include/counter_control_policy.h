#ifndef COUNTER_CONTROL_POLICY_H
#define COUNTER_CONTROL_POLICY_H

#include <stdint.h>
#include "ota.h"

/* Config-command frames are six bytes:
   [cmd, 0x00, arg_lo, arg_hi, 0xA5, 0x5A] */
#define COUNTING_ACTION_RUN    0
#define COUNTING_ACTION_PAUSE  1
#define COUNTING_ACTION_TOGGLE 2

#define COUNTER_STATUS_PAUSED_FLAG 0x01

static inline int CounterControlMagicValid(const uint8_t *frame, uint16_t len)
{
    return frame != 0 && len == 6 && frame[1] == 0 &&
           frame[4] == 0xA5 && frame[5] == 0x5A;
}

static inline uint16_t CounterControlArg(const uint8_t *frame)
{
    return (uint16_t)frame[2] | ((uint16_t)frame[3] << 8);
}

static inline int CounterControlCommandValid(const uint8_t *frame, uint16_t len)
{
    if(!CounterControlMagicValid(frame, len))
    {
        return 0;
    }
    switch(frame[0])
    {
        case CMD_IAP_SET_COUNTING:
            return CounterControlArg(frame) <= COUNTING_ACTION_TOGGLE;
        case CMD_IAP_CLEAR_COUNTER:
        case CMD_IAP_GET_STATUS:
        case CMD_IAP_DECREMENT_COUNTER:
            return CounterControlArg(frame) == 0;
        default:
            return 0;
    }
}

static inline uint8_t CounterNextPaused(uint8_t paused, uint16_t action)
{
    if(action == COUNTING_ACTION_PAUSE)
    {
        return 1;
    }
    if(action == COUNTING_ACTION_RUN)
    {
        return 0;
    }
    return paused ? 0 : 1;
}

static inline uint8_t CounterStatusFlags(uint8_t paused)
{
    return paused ? COUNTER_STATUS_PAUSED_FLAG : 0;
}

static inline int CounterCountingAllowed(uint8_t paused)
{
    return paused ? 0 : 1;
}

#endif
