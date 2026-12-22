# A shorter camera on the existing J50

The first sample to request is [Renheng OV5640 50 mm, 24AF, 72°](https://item.taobao.com/item.htm?id=816198271497&skuId=5513906920699). The option was listed at CNY 37.98 when reviewed on 22 December 2026. Check the selected option again before purchase. It must be the **24AF autofocus** variant. The listing includes several incompatible configurations.

The main board keeps the same horizontal Hirose connector, the same optical axis, the same battery and the same passives. The seller has not confirmed the pin table, supplied length datum, tip or factory drawing for this specific variant. The STEP file illustrates a length assumption on the reference camera envelope. It is separate from the fitted BOM.

![Camera flex length comparison](Tail-options-en.png)

| Input | Supplied baseline | First sample request |
|---|---|---|
| Module | [Seeed 114993115](https://www.seeedstudio.com/OV5640-Camera-for-XIAO-ESP32S3-Sense-With-Heat-Sink-p-5739.html) | Seller item 816198271497, option 5513906920699 |
| Total length | 70.50 mm | Assume 50.00 mm |
| Rigid head allowance | 8.50 mm | Assume 8.50 mm |
| Attached tail including the tip | 62.00 mm | 41.50 mm under this assumption |
| Reinforced end | 4.00 mm | Assume 4.00 mm |
| Bendable length | 58.00 mm | 37.50 mm |
| Peak Z above the desk | 25.16 mm | 20.51 mm |
| Route | Six bends | Four bends, radii 1.50, 1.50, 2.85 and 2.00 mm |

The attached flex on the [reference drawing, page 3](https://files.seeedstudio.com/wiki/OV5640_for_ESP32S3_sense/OV5640_Datasheet.pdf#page=3) sets the length. Cutting it would remove the contact finish and stiffener. Keep the stock assembly intact. Exclude the two loose kit heatsinks from this fit model and verify heat rejection separately.

## What was tested

[Eight CAD scenarios](Routing-scenarios.json) vary the flexible length, width and end reinforcement. Seven fit without a solid intersection. On the assumed 50.00 mm overall route, a 4.00 mm end leaves 0.39 mm to BAT2 at the first bend. A 4.50 mm end makes the bend intersect the pack envelope by 2.847 mm³. The model also checks a 50.00 mm tail in case the catalogue length excludes the head. All fits are nominal. Cell expansion, bend strain, connector retention and assembly allowance need samples.

The [21 mm retail choice](https://item.taobao.com/item.htm?id=816198271497&skuId=5513906920697) was listed at CNY 35.28. If 21.00 includes both an 8.50 head and a 4.00 end, just 8.50 can flex. The current mount needs **10.70 mm even in a straight line** between the two exits. This option stays out of the build.

A useful independent check is [KLT-PAA40-OV5640-1B V1.0](https://www.kailaptech.net/KLT/EN/PDF/KLT-PAA40-OV5640-1B%20V1.0%20ESP32%205MP%20OmniVision%20OV5640-1B%20DVP%20Parallel%20Interface%20ESP32%20Auto%20Focus%20Camera%20Module.pdf). Its 21.25 mm drawing specifies 2.8 V I/O on pin 11 and NC on pin 23. PM1 uses 1.8 V and autofocus ground at those locations. That is a different manufacturer's module. Its pin definitions do not establish the Renheng pinout.

## Acceptance for a sample

Ask the vendor for the exact revision, contact side, pin 1, every pin, power sequence, standby behaviour, autofocus driver, lens axis and focal range. Record the results in [Camera-interface.csv](../Camera-interface.csv). J50 pin 10 on PM1 has C49 for core decoupling only. Pin 11 is IO18, pin 23 is ground and pin 24 is AV28. Check pin 8, which is grounded on this board. Do not connect any unknown module to E15 for identification.

The [Hirose FH34SRJ drawings](https://datasheet.lcsc.com/datasheet/pdf/4fa13630ce538d3df6cea685e5f75b4e.pdf?productCode=C324726) give a reference contact length of 1.5 ± 0.3 and a stiffener reference of 2.5 ± 0.3 mm. Even the baseline uses 2.50 and 4.00 mm. Verify insertion depth, latch clearance, wipe, insulation and pull-out before release. Request a sectioned or transparent mating sample and the minimum allowed installed and service bend radii.

For the nominal 50 mm study, open [Length-study-50mm.step](Length-study-50mm.step). For the shorter made-to-order drawing, see the [35 mm request](../Short-camera/README.md).

