# Dock protocol reference

This C11 model describes the decisions the dock should make. It has no microcontroller startup code, GPIO writes or flash target. Its outputs are fields in a structure. All times and thresholds are review inputs. Keep any power stage isolated during digital testing.

Run the host tests from this directory with assertions enabled.

```sh
cc -std=c11 -Wall -Wextra -Werror -pedantic -O2 dock.c test.c -o model
./model
```

The expected final line includes 27 interrupted operations, all 256 status bytes, two valid status patterns and 309 checked stops. A synthetic device ID exercises the single-peer protocol. A check byte detects transmission errors. It provides no proof of ownership or device authenticity.

## Signal assignments

| E60 U1 | Function | Idle and operation |
|---|---|---|
| PD0 | PROBE | High impedance when idle. Drive high only through R10 during discovery and the handover. |
| PA1 | PULSE | Low. Q4 is the open-drain driver during the exchange. |
| PD6 | READ | Digital input through R15. A driven high in the supply state cannot show continued presence. |
| PC0 | ARM | Low. Enables U2 after the reply passes. |
| PA2 | LINK | Low. Enables Q3 and Q5 after the reserve rail settles. |
| PD4 / A7 | LOAD_ADC | Observe the high-side shunt through U3 and R9. |
| PC1 | FAULT_N | Active low, externally pulled up. Any assertion trips the model. |
| PC2 | STATUS | D3 indicates a qualified load. The battery charger alone determines end of charge. |
| PD1 | SWIO | Remains available for a fixture. |

Use the [CH32V003F4P6 documentation](https://www.wch-ic.com/products/CH32V003.html) to design the clock, reset, watchdog, ADC calibration and fail-safe port initialisation. Establish real timeouts and a hardware-safe state before connecting any output. The model assumes a functioning scheduler. It cannot remove power when the processor itself has stopped.

## Transaction

1. Reset to OFF. A high line before discovery, abnormal shunt offset or asserted fault prevents a probe.
2. Apply the weak rail through 1.5 kΩ. Check idle recovery. Send a standard-speed reset and check presence. Use Read ROM (33h), family 3Ah and the ROM check byte. Assume one slave. Do not run this procedure on a multidrop bus.
3. Reset, check presence again, then Match ROM (55h) and send the entire ROM. Use PIO Access Write (5Ah) with FEh followed by 01h. Require AAh and a complementary status byte. Bits 1 and 0 must read low and bit 3 high. Bit 2 is the unused PIOB pin level. The accepted bytes are 3Ch and 78h.
4. Hold PULSE low. Keep PROBE enabled while ARM builds the isolated reserve. The model allows LINK after 2 ms of reserve settling if FAULT_N is high, READ is high and the shunt still reads near zero. Confirm the timing on real parts. Turning on LINK disables the pulldown via Q5. Return PROBE to high impedance. No further 1-Wire pulses are allowed while the main supply is connected.
5. Allow 2 ms to establish load. Then require a rise of at least six counts above the pre-probe reading. A low line, fault, invalid operation, late sample, overcurrent, loss of load or session timeout removes the power request. Disconnect LINK before dropping ARM. No automatic retry after a trip. The bench session limit is ten minutes. This is not a full charge algorithm.

The model consumes byte transactions. The hardware adapter must report timeouts as failures and service faults throughout the exchange. Suggested initial scope targets are a 620 µs reset, presence sample at 72 µs after release, 6 µs short low, read at about 12 µs from the falling edge, 65 µs write-zero low and 80 µs bit period. Verify the rise, jitter, recovery and input thresholds on the actual assembly against the [DS2413 timing tables and figures 6–8](https://www.analog.com/media/en/technical-documentation/data-sheets/DS2413.pdf).

## Limits to resolve before applying power

- [Bench-limits.json](../Bench-limits.json) gives an explicit static model of the weak pull-up. The transition between reset clamp states, dropout during low bits and parasitic charging are not represented. Check the first and last bit of each transfer and PIOA under the extra Q10 load.
- E15 U19 now uses the 4.63 V, type B supervisor. Its nominal 40 µs release is specified under test conditions. At low overdrive the actual delay and drop across the two leaf contacts, R8 and the switches matter. Require stable RAW, BUS and VDD on a scope. Check for repeated resets when the chargers start.
- The 10-bit ADC thresholds of 4 counts for baseline, 6 counts of minimum rise and 505 counts of upper trip are starting values. At 5.03 V the minimum rise represents about 1.79 mA. Verify offset, quantisation and noise at both ends. The two millisecond acquisition window can leave the output on briefly after a last-moment removal. The 500 µs sample deadline is a software requirement. Neither value is a measured cutoff time.
- R30 provides a small BUS load only when the mouse power path is enabled. USB takeover, a dirty contact, leakage or a foreign resistor can defeat an inference based on current alone. Test two-source handover, removal, stuck lines, bounce, shorts, false targets and component failures. An independent cutoff and validated protection are required before unattended operation.
