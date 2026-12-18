# 16-step-sequencer

<img width="1130" height="771" alt="Screenshot 2026-12-18 143419" src="https://github.com/user-attachments/assets/a39ff215-0063-4e6c-aea9-818b046e12d8" />
(update when made!)
<img width="702" height="620" alt="Screenshot 2026-12-18 141223" src="https://github.com/user-attachments/assets/a75be70f-e4af-4af2-a2b7-74d44229dca0" />
Pretty typical schematic, uses all pins of rp2040. The cool trick here is the extra diode used on the first led for lowering the VDD voltage so the data line voltage is in spec, and then the first led steps up the signal to 4.5v ish.
<img width="629" height="787" alt="Screenshot 2026-12-18 141151" src="https://github.com/user-attachments/assets/9057f497-7c5d-46e2-84bd-f5677f56e253" />
PCB uses ground pours on both sides, and since the leds are so close I used lots of vias to give the ground a low resistance path to the ground pin on the xiao. The xiao is on the bottom while the screen is on top. (ignore the clearance violations jlc is fine with it).
<img width="513" height="795" alt="Screenshot 2026-12-18 141329" src="https://github.com/user-attachments/assets/de17c3eb-679f-472a-9986-5ff9f241f4c8" />
Top half sits on top of the bottom half, its your choice to glue it or not, I am not.

Bill of Materials:
- 1 Seeed XIAO RP2040
- 17 1N4148 diodes (THT, DO-35)
- 16 MX-Style switches
- 16 Keycaps
- 1 0.91in OLED display (128x32)
- 16 SK6812 MINI-E LEDs
- 3D Printer filament (for both halves of case)
