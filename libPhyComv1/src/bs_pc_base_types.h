/*
 * Copyright 2018 Oticon A/S
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#ifndef BS_PC_BASE_TYPES_H
#define BS_PC_BASE_TYPES_H

#include "bs_types.h"

#ifdef __cplusplus
extern "C"{
#endif

typedef uint32_t pc_header_t;

/** Message headers: **/
/* The device wants to wait */
#define PB_MSG_WAIT          0x01
/* The device is disconnecting from the phy or viceversa: */
#define PB_MSG_DISCONNECT  0xFFFF
/* The device is disconnecting from the phy, and is requesting the phy to end the simulation ASAP */
#define PB_MSG_TERMINATE   0xFFFE
/* The requested time tick has just finished */
#define PB_MSG_WAIT_END      0x81
/* The device wants to wait (v2 API), followed by a pb_waitv2_t */
#define PB_MSG_WAITV2        0x21
/* The device wakes another device (v2 API), followed by a pb_wake_t.
 * The Phy does not respond: the device follows it with its next request */
#define PB_MSG_WAKE          0x03
/* A v2 wait has finished, followed by a pb_waitv2_done_t */
#define PB_MSG_WAITV2_END    0xA1

/**
 * Structure following a PB_MSG_WAIT command
 */
typedef struct __attribute__ ((packed)) {
  bs_time_t end;
} pb_wait_t;

/* pb_waitv2_t.options: another device may end this wait early with PB_MSG_WAKE */
#define PB_WAITV2_WAKEABLE   0x1

/**
 * Structure following a PB_MSG_WAITV2 command
 */
typedef struct __attribute__ ((packed)) {
  /* Time at which the wait ends, unless the device is woken before */
  bs_time_t end;
  /* Bitmask of PB_WAITV2_* options. Unknown bits are a protocol error */
  uint32_t options;
} pb_waitv2_t;

/**
 * Structure following a PB_MSG_WAITV2_END response
 */
typedef struct __attribute__ ((packed)) {
  /* Time at which the wait ended: pb_waitv2_t.end, or earlier if woken */
  bs_time_t end;
} pb_waitv2_done_t;

/**
 * Structure following a PB_MSG_WAKE command
 */
typedef struct __attribute__ ((packed)) {
  /* Device number of the device to wake */
  uint32_t device;
} pb_wake_t;

#ifdef __cplusplus
}
#endif

#endif
