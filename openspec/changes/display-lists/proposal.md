# Display lists built in the MCU

**Status: implemented**, untested on hardware

**Platforms:** all. The DMA transfer is IMX only; the Original sends the same lists over SPI without DMA.

## Why
The UI redraws slowly and the display code takes CPU time from everything else running in the main loop. Polyend Tracker CE 1.1.0 rewrote how frames reach the FT812 display chip: the UI draws about 3 to 4 times faster, and display CPU drops about 5 to 10 times on Plus and Mini and 3 to 5 times on the Original.

## What changes
Ported from upstream, with each commit's author kept (`git cherry-pick -x`):

| Upstream | What it does |
| :--- | :--- |
| `9eb56ae` | Do not write to a display control after it is destroyed (needed by the rest) |
| `9d6d10a` | Build each control's display list in the MCU and write only what changed to the chip; an unchanged frame is not sent |
| `72ef6e4` | Send display lists by DMA on IMX while the main loop carries on |
| `5425d7f` | Draw the boot logo, battery and test screens without the coprocessor |
| `7ad3e70` | Remove the unused video stream and its DMA code |
| `72c93d0` | Fix bitmap transforms, ROM font metrics cache, DMAMUX and swap sync |

## Differences from upstream
- **Sample memory:** upstream made Plus and Mini sample memory 96 KB smaller for the display lists, alongside its 6 MB `.psyn` pool. We keep our `SAMPLE_MEMORY_SIZE`: the lists take about 90 KB of `EXTERNAL_RAM` (Original 97.4% to 97.9%, Plus and Mini 95.9% to 96.0%) and about 3 KB of `SRAM_DTC` (Plus 95.9% to 96.8%), which fits on all three devices.
- **Our controls:** the Inserts page EQ curve and meters, the all tracks view, row shading and synth badges only use display-list commands, or coprocessor commands that the MCU now expands (text, number, gradient, bitmap set-up), so they need no changes.
