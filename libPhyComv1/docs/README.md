## Introduction

This library provides a basic set of functions for low level communication
between devices and a Phy.

Is also provides a (very rarely needed) API devices can use to communicate
directly in between them independently of the Phy.


## Basic IPC functions

Normal devices will not use this library alone, but together with one dedicated
for a particular Phy IPC, like for example the ext_2G4_libPhyComv1.

Only simple ancillary devices, like the handbrake or the time monitor, will
use this library alone as their operations are not linked to any particular Phy.

This library provides a basic API:

  * for devices to connect and disconnect from a Phy
  * for a Phy to connect to devices
  * for either to send and receive messages to the other
  * And for sending and responding to "wait" commands.
    A wait command being an indication from a device to
    the Phy, telling that it does not need to interact with
    the Phy until the point in time indicated in the command.
    And for which the Phy will respond when that point in time
    has been reached.
    For the device, both blocking and nonblocking calls to
    request a wait are provided.
  * And for "wakeable" waits (v2 API, see below).

### Wakeable waits (v2 API)

A device which talks to other devices over something else than the Phy
(for example a socket carrying HCI traffic between a host and a controller,
or a test tool driving a device) cannot know in advance when the other side
will send it something. With plain waits, it has to wake periodically to
check, which costs a Phy round trip every period and adds up to one period of
latency.

Instead, such a device may request a v2 wait (`PB_MSG_WAITV2`, followed by a
`pb_waitv2_t`) with the `PB_WAITV2_WAKEABLE` option. The other device, after
sending its data, sends `PB_MSG_WAKE` (followed by a `pb_wake_t` with the
device number to wake) before its own next request. The Phy then ends the
wakeable wait at the waker's current time. The Phy does not respond to
`PB_MSG_WAKE`.

The Phy responds to a v2 wait with `PB_MSG_WAITV2_END` followed by a
`pb_waitv2_done_t`, which holds the time at which the wait actually ended.

Rules:

  * Only v2 waits with the `PB_WAITV2_WAKEABLE` option can be woken.
    Waking a device which is not in such a wait (because it is in a plain
    wait, transmitting, receiving, or it is the waker itself), or whose wait
    ends at the current time anyhow, has no effect.
    Therefore, before requesting each wakeable wait, a device should check
    if it already received data from other devices.
  * A device may only request a wakeable wait if its own simulated time
    equals the time at which it sends the request (that is, it does not
    run ahead of the Phy): an early wake must not end in its past.
  * Wakes are processed in the Phy's normal order, so simulations remain
    deterministic: the order of devices woken at the same time is given by
    the order in which the Phy handles their wait ends.
  * The Phy reads the first request of every device before the simulation
    starts, so a device shall not rely on wakes from other devices before it
    has received its first response from the Phy.
  * Unknown `pb_waitv2_t.options` bits are a protocol error.
  * A Phy which does not support the v2 API will fail on these requests,
    so devices shall only use them with a Phy which does.

Some more information can be found in the source files.


## Backchannels

This is an API simulated devices can use to communicate with each other
independently of the Phy, for example to exchange side information in between
test code.
More information can be found in the
[source file bs_pc_backchannel.c](../src/bs_pc_backchannel.c)

It is very rare a device will need to use this, as usually it will be easier
to write the device testcode without sharing status information with other
devices testcode.
