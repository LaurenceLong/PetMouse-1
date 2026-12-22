/* SPDX-License-Identifier: MIT
 * PetMouse 1 · E60. Deterministic bench model. No electrical I/O.
 * The test harness supplies logical inputs and records hypothetical outputs.
 */
#ifndef PETMOUSE_DOCK_H
#define PETMOUSE_DOCK_H
#include <stdint.h>
#include <stdbool.h>

enum phase { OFF, DISCOVERY, RESERVE, ACQUIRE, SUPPLY, TRIPPED };
enum reason { CLEAR, INVALID, LIVE, FAULT, ABSENT, ROM, RESPONSE, CONTACT,
              CURRENT, NO_LOAD, TOO_LATE, EXPIRED, STOP };
enum bus_op { RESET_PRESENCE, WRITE_BYTE, READ_BYTE, IDLE_HIGH };
/* Write returns 1 on completion. A read returns [0,255]. Other operations
 * return 1 on success. A timeout or interface error must return -1. */
typedef int (*exchange)(void *, enum bus_op, unsigned);
struct sample {
    bool high;             /* READ, PD6 */
    bool fault_n;          /* U2 open-drain output, PC1 */
    unsigned adc;          /* PD4, ten-bit code at VDD reference */
};
struct dock {
    enum phase phase;
    enum reason reason;
    bool probe, arm, link, red;
    unsigned zero;
    uint32_t epoch, last, started;
};
struct dock pm1_off(void);
void pm1_stop(struct dock *, enum reason);
void pm1_probe(struct dock *, struct sample);
void pm1_verify(struct dock *, uint32_t, exchange, void *);
void pm1_sample(struct dock *, uint32_t, struct sample);
#endif
