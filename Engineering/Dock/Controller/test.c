/* SPDX-License-Identifier: MIT
 * Host-only test fixture. The ROM is a synthetic protocol test vector.
 */
#include "dock.h"
#include <assert.h>
#include <stdio.h>

#ifdef NDEBUG
#error Run the reference tests with assertions enabled
#endif

struct step { enum bus_op op; unsigned byte; int result; };
static const struct step script[] = {
    {IDLE_HIGH,0,1}, {RESET_PRESENCE,0,1}, {WRITE_BYTE,0x33,1},
    {READ_BYTE,0,0x3a}, {READ_BYTE,0,7}, {READ_BYTE,0,0x21}, {READ_BYTE,0,9},
    {READ_BYTE,0,0x3c}, {READ_BYTE,0,0}, {READ_BYTE,0,0}, {READ_BYTE,0,0xd9},
    {RESET_PRESENCE,0,1}, {WRITE_BYTE,0x55,1},
    {WRITE_BYTE,0x3a,1}, {WRITE_BYTE,7,1}, {WRITE_BYTE,0x21,1}, {WRITE_BYTE,9,1},
    {WRITE_BYTE,0x3c,1}, {WRITE_BYTE,0,1}, {WRITE_BYTE,0,1}, {WRITE_BYTE,0xd9,1},
    {WRITE_BYTE,0x5a,1}, {WRITE_BYTE,0xfe,1}, {WRITE_BYTE,0x01,1},
    {READ_BYTE,0,0xaa}, {READ_BYTE,0,0x3c}, {IDLE_HIGH,0,1}
};
enum { COUNT = sizeof script / sizeof *script };
struct bus { struct dock *d; int n, fail, value; bool other; };
static int peer(void *ctx, enum bus_op op, unsigned value)
{
    struct bus *b = ctx;
    assert(b->d->phase == DISCOVERY && b->d->probe && !b->d->arm && !b->d->link);
    int i = b->n++;
    assert(i < COUNT && op == script[i].op && value == script[i].byte);
    if (i == b->fail) return b->value;
    if (b->other && i == 3) return 0x34;
    if (b->other && i == 10) return 0xa6;
    return script[i].result;
}
static const struct sample ready = {false, true, 1};
static const struct sample quiet = {true, true, 1};
static const struct sample load = {true, true, 13};
static const struct sample alarm = {true, false, 11};
static const struct sample shorted = {false, true, 0};
static const struct sample heavy = {true, true, 506};
static unsigned trips;
static void safe(struct dock d, enum reason why)
{
    assert(d.phase == TRIPPED && d.reason == why);
    assert(!d.arm && !d.link && !d.probe && !d.red);
    pm1_sample(&d, 500, load);
    assert(d.phase == TRIPPED && !d.link && !d.probe && !d.arm);
    ++trips;
}
static void begin(struct dock *d, uint32_t now)
{
    *d = pm1_off();
    pm1_probe(d, ready);
    struct bus b = {d,0,-1,-1,false};
    pm1_verify(d, now, peer, &b);
    assert(b.n == COUNT && d->phase == RESERVE && d->arm && d->probe && !d->link);
}
static void transfer(struct dock *d, uint32_t t)
{
    begin(d,t);
    for (unsigned i=1; i<=4; ++i) {
        pm1_sample(d, t+500*i, quiet);
        assert((i==4) == d->link);
    }
    assert(d->phase==ACQUIRE && !d->red && !d->probe && d->arm);
}
static void normal(struct dock *d, uint32_t t)
{
    transfer(d,t);
    for (unsigned i=5; i<=8; ++i) pm1_sample(d, t+500*i, load);
    assert(d->phase==SUPPLY && d->red && d->arm && d->link && !d->probe);
}
int main(void)
{
    struct dock d = pm1_off();
    pm1_probe(&d,quiet); safe(d,LIVE);
    d=pm1_off(); pm1_probe(&d,alarm); safe(d,FAULT);
    d=pm1_off(); pm1_probe(&d,(struct sample){false,true,5}); safe(d,CURRENT);
    d=pm1_off(); pm1_verify(&d,0,peer,NULL); safe(d,INVALID);
    for (int i=0; i<COUNT; ++i) {
        d=pm1_off(); pm1_probe(&d,ready);
        struct bus b = {&d,0,i,-1,false};
        pm1_verify(&d,0,peer,&b);
        assert(b.n==i+1 && d.reason!=CLEAR);
        safe(d,d.reason);
    }
    for (unsigned i=0; i<8; ++i) {
        d=pm1_off(); pm1_probe(&d,ready);
        struct bus b = {&d,0,10,0xd9 ^ (1<<i),false};
        pm1_verify(&d,0,peer,&b);
        safe(d,ROM);
    }
    d=pm1_off(); pm1_probe(&d,ready);
    struct bus other = {&d,0,-1,-1,true};
    pm1_verify(&d,0,peer,&other); safe(d,ROM);
    d=pm1_off(); pm1_probe(&d,ready);
    struct bus ack = {&d,0,24,0x55,false};
    pm1_verify(&d,0,peer,&ack); safe(d,RESPONSE);
    unsigned accepted = 0;
    for (int v=0; v<256; ++v) {
        d=pm1_off(); pm1_probe(&d,ready);
        struct bus b={&d,0,25,v,false};
        pm1_verify(&d,0,peer,&b);
        if (v==0x3c || v==0x78) {
            assert(d.phase==RESERVE && !d.link);
            ++accepted;
        } else safe(d,RESPONSE);
    }
    begin(&d,0); pm1_sample(&d,50,alarm); safe(d,FAULT);
    begin(&d,0); pm1_sample(&d,50,shorted); safe(d,CONTACT);
    begin(&d,0); pm1_sample(&d,501,quiet); safe(d,TOO_LATE);
    begin(&d,0); pm1_sample(&d,500,load); safe(d,CURRENT);
    transfer(&d,0); pm1_sample(&d,2150,heavy); safe(d,CURRENT);
    transfer(&d,0);
    for (unsigned i=5;i<=8;++i) pm1_sample(&d,500*i,quiet);
    safe(d,NO_LOAD);
    /* A high READ alone is insufficient when voltage is being driven. */
    normal(&d,0); pm1_sample(&d,4500,quiet); safe(d,NO_LOAD);
    normal(&d,0); pm1_sample(&d,4501,load); safe(d,TOO_LATE);
    normal(&d,0); pm1_sample(&d,4500,alarm); safe(d,FAULT);
    normal(&d,0); pm1_sample(&d,4400,heavy); safe(d,CURRENT);
    normal(&d,0); pm1_sample(&d,4300,shorted); safe(d,CONTACT);
    normal(&d,0); pm1_verify(&d,4000,peer,NULL); safe(d,INVALID);
    normal(&d,UINT32_MAX-3000u); pm1_stop(&d,STOP); safe(d,STOP);
    normal(&d,0); d.last=599999750u; pm1_sample(&d,600000000u,load); safe(d,EXPIRED);
    printf("OK  phases=6  exchange_faults=%d  status_bytes=256  valid_status=%u  safe_stops=%u\n",COUNT,accepted,trips);
    return 0;
}
