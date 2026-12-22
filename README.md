# PetMouse 1

**A little company between clicks.** PM1 is a Christmas gift for Sam Altman, Tibo Sottiaux and everyone at OpenAI. Thank you for ChatGPT and Codex, and a special thank-you to Tibo for the Codex desktop app.

[![PetMouse 1 with a Christmas greeting and an awake face on its black display](Images/Showcase.png)](https://github.com/LaurenceLong/PetMouse-1/releases/download/christmas-2026/01-Meet-PetMouse.mp4)

[Watch Meet PetMouse (1 min 8 s)](https://github.com/LaurenceLong/PetMouse-1/releases/download/christmas-2026/01-Meet-PetMouse.mp4) · [Open the 45-page atlas](PM1-Design-Atlas.pdf) · [Read the letter](LETTER.txt) · [Download the complete offline edition](https://github.com/LaurenceLong/PetMouse-1/releases/download/christmas-2026/PetMouse-1-Christmas-2026.zip)

A hand on the shell should find an ordinary mouse. When the hand leaves, a pair of eyes could wake up on the palm rest. A sprung carriage would lower two narrow wheels so PM1 could move, turn in place and return to its contact dock.

**This is an independent digital design study.** The films are CAD animations. There is no verified physical prototype, production release or target firmware. Read the [engineering review](Engineering/REVIEW.md) before fitting parts. Leave cells, the OLED and unknown camera modules disconnected. Power budget, motor torque, cam phase, charge protection and panel sequencing remain open.

## Explore the gift

Unpack the complete edition before opening **START.html**. It includes both films, English captions, an offline WebGL 2 model, drawings, engineering files and the letter. Select a part in the viewer to see its reference. Move the carriage, compare three camera routes and inspect the dock with the canopy removed.

| Film | Duration | Look for |
|---|---|---|
| [01 · Meet PetMouse](https://github.com/LaurenceLong/PetMouse-1/releases/download/christmas-2026/01-Meet-PetMouse.mp4) | 01:08 | Motion at 00:26, docking at 00:41, recharging at 00:51 and Christmas wishes at 01:01 |
| [02 · Assembly](https://github.com/LaurenceLong/PetMouse-1/releases/download/christmas-2026/02-Assembly.mp4) | 02:06 | Fit the drive at 00:28, lock the rear flex tails at 01:00 and build the dock from 01:31 |

This repository contains the editable KiCad projects, CAD exchanges, original viewer source and [viewer build instructions](Viewer/README.md). Unzip [PM1.step.zip](Engineering/Mechanical/PM1.step.zip) and [PM1-E15.step.zip](Engineering/Mechanical/PM1-E15.step.zip) in their folder for the two largest STEP files. The [full release](https://github.com/LaurenceLong/PetMouse-1/releases/tag/christmas-2026) also includes the GLB, ready-to-open viewer, player and films. Film links here point to release assets.

## Inside PM1

| Assembly | Design intent | Review material |
|---|---|---|
| Shell | 121.00 × 71.69 × 42.48 mm, with the rear camera behind one flush Ø7.40 mm cover | [Member positions](Engineering/Tables/World.csv) · [Parts and materials](Engineering/Tables/Mechanical-parts.csv) |
| Scroll wheel | A 6.60 mm tread sits in a 7.64 mm opening with a rounded lip. Check switch travel and feel on first articles | [Scroll wheel detail](Engineering/Mechanical/Sections/19-Scroll-rim.svg) · [Section DXF](Engineering/Mechanical/Sections/19-Scroll-rim.dxf) · [Motion samples](Engineering/Checks/Scroll-opening.json) |
| Drive | Two 0714 A right-angle gearmotors, 51.10 mm track, Ø18.90 mm tyres and four carriage springs | [Lift table](Engineering/Tables/Cam.csv) · [Load estimate](Engineering/Checks/Loads.json) · [Wear cases](Engineering/Tables/Foot-wear.csv) |
| Optics | PMW3360 with matched LM19-LSI lens and light guide. Four separate downward reflectance channels | [Order references](Engineering/Tables/BOM.csv) · [First articles](Engineering/Tables/FirstArticle.csv) |
| Rear bay | Horizontal J50 and an intact Seeed 114993115 reference tail. A shorter retail module still needs a drawing and a sample | [50 mm study](Engineering/Alternatives/Retail-camera/README.md) · [24-pin matrix](Engineering/Alternatives/Camera-interface.csv) · [35 mm enquiry](Engineering/Alternatives/Short-camera/README.md) |
| Charging | A guide tongue and two concealed leaves. The dock probes one peer before enabling the main path | [Station](Engineering/Dock/README.md) · [C11 host model](Engineering/Dock/Controller/README.md) · [Limits](Engineering/Dock/Bench-limits.json) |

[![Carriage, return springs and two wheel drives in the assembly film](Images/Assembly-film.png)](https://github.com/LaurenceLong/PetMouse-1/releases/download/christmas-2026/02-Assembly.mp4)

## Read and check the electronics

Open the projects in KiCad 10.0.9 with their local footprint, symbol and model folders intact. Start with [E15](Engineering/KiCad/E15/E15.kicad_pro) for the mouse or [E60](Engineering/KiCad/E60/E60.kicad_pro) for the dock. The other five projects cover E20 side keys, E21 scroll and middle click, E33 indicator, E11 palm electrode and E57 display pitch conversion.

- [Pins](Engineering/Tables/Pins.csv), [positions](Engineering/Tables/Positions.csv), [sources](Engineering/Tables/Sources.csv) and [packages](Engineering/Tables/Packages.csv) record the mouse population. The [dock BOM](Engineering/Dock/E60-BOM.csv) is separate.
- [Harness endpoints](Engineering/Tables/Harness.csv) and [mating coordinates](Engineering/Tables/Mating.csv) cover the off-board joints. Treat formed lengths as routing references.
- The [project reports](Engineering/Checks/Project-checks.json) record the rule checks. The [cross-check](Engineering/Checks/Tables-vs-KiCad.json) covers 1,110 numbered lands. The locally formed contact tabs still need a fabricator-approved flex stack and finish.
- [Review the 35 first-article checks](Engineering/Tables/FirstArticle.csv). Empty result fields are intentional. Record physical evidence against a hardware revision.
- The [dock logic](Engineering/Dock/Controller/) is a C11 host reference. It has no target pin driver. Follow the included test instructions with the power output isolated.

## Share and improve

An especially useful contribution would be a dimensioned 0714 type A drawing, measured shaft torque at a stated current, or a verified short camera pin table. Include the exact part revision and test conditions. Only share material you have permission to publish.

- Hardware designs are licensed under [CERN-OHL-P-2.0](LICENSES/CERN-OHL-P-2.0.txt).
- Original software is licensed under [MIT](LICENSES/MIT.txt).
- Original documentation and media are licensed under [CC BY 4.0](LICENSES/CC-BY-4.0.txt).

See the [scope and credits](NOTICE.md). PetMouse 1 is an independent project created with ChatGPT and Codex.
