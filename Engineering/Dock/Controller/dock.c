/* SPDX-License-Identifier: MIT
 * A byte-level reference model, deliberately independent of GPIO and clocks.
 * All limits are hypotheses for bench validation. See README.md.
 */
#include "dock.h"
#include <stddef.h>

enum {
    ZERO_MAX = 4, RISE_MIN = 6, ADC_MAX = 505,
    SETTLE_US = 2000, RESERVE_MAX_US = 3000, QUALIFY_US = 2000,
    WATCH_US = 500, SESSION_US = 600000000
};
struct dock pm1_off(void) { return (struct dock){0}; }

void pm1_stop(struct dock *d, enum reason why)
{
    d->link = false;
    d->arm = false;
    d->probe = false;
    d->red = false;
    d->reason = why;
    d->phase = TRIPPED;
}

static bool ok(struct dock *d, struct sample s)
{
    if (!s.fault_n) pm1_stop(d, FAULT);
    else if (s.adc > ADC_MAX) pm1_stop(d, CURRENT);
    else return true;
    return false;
}

void pm1_probe(struct dock *d, struct sample s)
{
    if (d->phase != OFF || d->probe || d->link || d->arm) {
        pm1_stop(d, INVALID);
        return;
    }
    if (!ok(d, s)) return;
    if (s.high) { pm1_stop(d, LIVE); return; }
    if (s.adc > ZERO_MAX) { pm1_stop(d, CURRENT); return; }
    d->zero = s.adc;
    d->phase = DISCOVERY;
    d->probe = true;
}

static uint8_t crc8(const uint8_t *bytes, unsigned n)
{
    uint8_t c = 0;
    for (unsigned i = 0; i < n; ++i) {
        c ^= bytes[i];
        for (unsigned b = 0; b < 8; ++b)
            c = (uint8_t)((c >> 1) ^ ((c & 1u) ? 0x8cu : 0u));
    }
    return c;
}
static bool reply(int v)
{
    /* Bits 7:4 must complement 3:0. PIOB is not externally driven.
     * Require its latch high, PIOA latch low and PIOA pin low. */
    return v >= 0 && v <= 255 && (((v >> 4) ^ v) & 15) == 15 &&
           (v & 11) == 8;
}

void pm1_verify(struct dock *d, uint32_t completed, exchange io, void *ctx)
{
    uint8_t id[8];
    if (!io || d->phase != DISCOVERY || !d->probe || d->arm || d->link) {
        pm1_stop(d, INVALID);
        return;
    }
    /* A single peer only. Every call below has a finite timeout in the
     * adapter contract. 'completed' is the end of the scripted exchange. */
    if (io(ctx, IDLE_HIGH, 0) != 1 ||
        io(ctx, RESET_PRESENCE, 0) != 1 ||
        io(ctx, WRITE_BYTE, 0x33) != 1) {
        pm1_stop(d, ABSENT);
        return;
    }
    for (unsigned i = 0; i < sizeof id; ++i) {
        int v = io(ctx, READ_BYTE, 0);
        if (v < 0 || v > 255) { pm1_stop(d, ROM); return; }
        id[i] = (uint8_t)v;
    }
    if (id[0] != 0x3a || crc8(id, 7) != id[7]) { pm1_stop(d, ROM); return; }
    if (io(ctx, RESET_PRESENCE, 0) != 1 ||
        io(ctx, WRITE_BYTE, 0x55) != 1) { pm1_stop(d, ABSENT); return; }
    for (unsigned i = 0; i < sizeof id; ++i)
        if (io(ctx, WRITE_BYTE, id[i]) != 1) { pm1_stop(d, ROM); return; }
    if (io(ctx, WRITE_BYTE, 0x5a) != 1 ||
        io(ctx, WRITE_BYTE, 0xfe) != 1 ||
        io(ctx, WRITE_BYTE, 0x01) != 1 ||
        io(ctx, READ_BYTE, 0) != 0xaa || !reply(io(ctx, READ_BYTE, 0)) ||
        io(ctx, IDLE_HIGH, 0) != 1) {
        pm1_stop(d, RESPONSE);
        return;
    }
    /* No bus command is legal hereafter. PULSE stays low and the weak
     * PROBE path stays active until the main path takes over. */
    d->phase = RESERVE;
    d->arm = true;
    d->started = d->last = d->epoch = completed;
}

void pm1_sample(struct dock *d, uint32_t now, struct sample s)
{
    if (d->phase == TRIPPED) return;
    if (!ok(d, s)) return;
    if (d->phase != RESERVE && d->phase != ACQUIRE && d->phase != SUPPLY) {
        pm1_stop(d, INVALID);
        return;
    }
    /* Unsigned elapsed time, including wrap. Assume a monotone clock and
     * a separate supervisor that removes power if sampling ever stalls. */
    if (now - d->last > WATCH_US) { pm1_stop(d, TOO_LATE); return; }
    d->last = now;
    if (!s.high) { pm1_stop(d, CONTACT); return; }
    if (now - d->started >= SESSION_US) { pm1_stop(d, EXPIRED); return; }
    if (d->phase == RESERVE) {
        if (s.adc > ZERO_MAX) { pm1_stop(d, CURRENT); return; }
        if (now - d->epoch > RESERVE_MAX_US) { pm1_stop(d, TOO_LATE); return; }
        if (now - d->epoch >= SETTLE_US) {
            d->phase = ACQUIRE;
            d->epoch = now;
            d->link = true;
            d->probe = false;
        }
        return;
    }
    /* READ reflects our own 5 V source while LINK is high. It cannot
     * prove continuing presence. Use the differential load measurement. */
    if (d->phase == ACQUIRE && now - d->epoch < QUALIFY_US) return;
    if (s.adc < d->zero + RISE_MIN) { pm1_stop(d, NO_LOAD); return; }
    d->phase = SUPPLY;
    d->red = true;
}
