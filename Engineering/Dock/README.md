# The PM1 dock

A small guide tongue enters the recess below the mouse nose. Only the two rounded leaf tips emerge through the front windows. The left tip in plan view carries a weak discovery signal. The dock can switch that contact to its main supply after the mouse replies.

**Review hardware only.** The motorised approach, contact force, power exchange and fault response need physical validation. Do not connect a cell, a computer or a general-purpose charger. The [controller](Controller/README.md) is a host model with no hardware driver.

## Start with the right assembly

Open [PM1-Dock.step](PM1-Dock.step) for the complete dock and [E60-PCBA.step](E60-PCBA.step) for its populated board. Both are in the same millimetre frame as the mouse. F01 and F02 are shown at the seated position. [F02-Leaf-free.step](F02-Leaf-free.step) shows the right spring unloaded. The other leaf is mirrored in X. The [interface coupons](../Mechanical/Dock-interface/) isolate the front opening for wear studies. Their cut-down shell pieces are not additional parts to install.

| Datum | Nominal |
|---|---|
| Floor and guide underside | Z = 0 |
| Body | 71.80 wide, 39.50 deep behind the front face, 11.20 high |
| Front face / back wall | Y = −63.60 / −103.10 |
| PCB centre / axes | (0, −89.45), local +Y toward mouse, parts up |
| PCB outline | 64.00 × 24.40, R1.40 corners, 1.60 thick, two copper layers |
| Bare board top / face of top copper | Z = 5.35 substrate reference, with recessed modelled face lands |
| Contact pitch / centre | 29.00, X = ±14.50, Y = −60.095 when seated |
| Contact / pad height | Z = 9.03 / 9.13 |
| Full compression travel | 0.75 in Y |
| Rear USB-C shell / opening | 8.94 × 3.16 / 9.26 × 3.48, face 0.45 behind the housing |

The nominal 0.16 clearance around the rear connector is close to the 0.14 radial play at the board locators and the 0.091 vertical capture gap. Check connector position, plating, board thickness, mould shrinkage, lid bow and plug overmould together. The assembled recess needs physical gauges in both insertion orientations.

## Bench assembly sequence

1. Inspect the F05 cradle. Deburr the two windows and the guide without changing the radii. Fit the four F09 pad pieces into their rebates. Check the floor on a surface plate.
2. With the source disconnected, slide the E60 USB shell into the open half of the rear port and lower the board onto four seats, using the two locating pilots. The [KiCad project](../KiCad/E60/E60.kicad_pro) includes schematic, placement and routed copper. Resolve the production stack with the board house.
3. Seat the two spring roots in their channels. Form and tin F07 on a fixture before final placement. Join RAW to W1 and GND to W2. Keep solder and adhesive outside the moving lengths. Inspect for wick-up, exposed conductors, crest position, shorts and strain at both roots.
4. Retain the F10 diffuser under the F04 canopy. Centre the small exit over D3. Dry-fit the canopy. Check for pilot binding, pinched wires, spring clearance and USB alignment.
5. F08 enters from underneath. Develop blind holes, thread process, driver access and torque on coupons first. The STEP shows outer thread diameters only. Check wall breakthrough, boss damage, creep and pull-out before any powered work.
6. Use a fixture to restrain the dock. Mate a passive gauge first, then a protected emulator. Do not infer friction or a stable stop from a CAD contact.

The two formed F07 links each have a 9.271 mm centreline, two 60° arcs at R1.90, 1.39 exposed at the root and 3.041 at the board. These are geometry references. Establish strip, forming and trim allowances on samples. The proposed 0.14 × 1.00 CuSn8 leaf develops over 31.320 mm. A simple beam estimate at the chosen stroke gives **about 0.019 N per tip**. It is a low starting force. Test contamination, bounce, wear, contact resistance, plating and cyclic set before choosing stock temper and preload. An ideal beam estimate cannot qualify a contact.

## What the checks cover

The [assembly report](../Checks/Dock-assembly.json) checks 7,755 inter-part pairs and samples ten board heights, eight lid heights and eleven leaf positions. The [wear study](../Checks/dock-wear.json) uses the same local nose surfaces and checks 40 combinations of relative skate heights, dock height and lateral error. The smallest tongue clearance is 0.191 mm, cheek clearance 0.175 mm and vertical tip margin 0.255 mm within that study. These values exclude manufacturing variation, debris, floor softness and impact.

## Electrical review

- J1 has two 5.1 kΩ sink terminations. There is no USB-PD negotiation or upstream power budget manager. The dedicated bench assumption is a regulated, current-limited 5.01–5.05 V **at E60**. Check droop, overshoot and the source limit separately. Keep VBUS and W1 inside component limits throughout switching.
- U2 is the [TPS2553DBVR-1](https://www.ti.com/lit/ds/symlink/tps2553.pdf) latch-off version. R3 = 150 kΩ ±1%. The published curves give approximately 154 / 179 / 209 mA minimum, typical and maximum thresholds including resistor endpoints. These estimates apply to U2. A downstream battery limit needs its own protection. The fault indicator is delayed.
- The common-source Q1/Q2 pair isolates the output during discovery. Q3 turns on the pair and Q5 suppresses the Q4 pulldown during transfer. Verify off-state leakage, reverse current and switch overlap on the bench.
- U3 is [INA190A2IDCKR](https://www.ti.com/lit/ds/symlink/ina190.pdf) with gain 50. R8 is [0.33 Ω](https://www.digikey.com/en/products/detail/yageo/RL1206FR-070R33L/2827990). LOAD_ADC is nominally 16.5 V/A. Validate sampling, offsets, start-up and fault recovery over temperature.
- On the mouse, [U18](https://www.analog.com/media/en/technical-documentation/data-sheets/DS2413.pdf) uses parasite power during discovery. After a valid latch write, Q10 requests power. [U19](https://www.ti.com/lit/ds/symlink/tlv803e.pdf) holds DOCK_ON low until the local rail recovers. Q1 on E15 inhibits the path when USB5 is present. U11 and U12 share BUS. Measure reverse blocking and supply handover, including simultaneous connection.

See the [handshake](Controller/README.md), [bench calculations](Bench-limits.json) and [first article sheet](../Tables/FirstArticle.csv). Never use an identification reply alone to approve a charging system.

