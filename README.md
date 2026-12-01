# MPMC Lab Programs

Collection of microprocessor / microcontroller lab programs: 8086 arithmetic, 8051 assembly and embedded C (LEDs, LCD, stepper motor, seven-segment), and ARM data-processing.

Every program has a detailed step-by-step explanation in [`EXPLANATION.md`](EXPLANATION.md) — the file names in the tables below link straight to it.

## 8086 Assembly (MASM/TASM)

Arithmetic on immediate values plus the data-transfer and multibyte programs, results kept in registers, all ending with `INT 03H` for inspection.

| File | Operation | Output |
|------|-----------|--------|
| [`add_8bit.asm`](EXPLANATION.md#add_8bitasm-lab-record-page-3) | 43H + 42H (`ADD AL, BL`) | AX = FF85H (AL = 85H) |
| [`add_16bit.asm`](EXPLANATION.md#add_16bitasm-lab-record-page-7) | 4326H + 1012H | AX = 5338H |
| [`sub_8bit.asm`](EXPLANATION.md#sub_8bitasm-lab-record-page-4) | 72H − 41H | AX = FF31H (AL = 31H) |
| [`sub_16bit.asm`](EXPLANATION.md#sub_16bitasm-lab-record-page-8) | 7321H − 1329H | AX = 5FF8H |
| [`mul_8bit.asm`](EXPLANATION.md#mul_8bitasm-lab-record-page-5) | 15H × 32H (`MUL BL`) | AX = 041AH |
| [`mul_16bit.asm`](EXPLANATION.md#mul_16bitasm-lab-record-page-9) | 1329H × 3715H (`MUL BX`) | DX:AX = 0043:4A9DH |
| [`div_8bit.asm`](EXPLANATION.md#div_8bitasm-lab-record-page-6) | 0015H ÷ 0007H (`DIV BX`) | AX = 0003H, DX = 0000H |
| [`div_16bit.asm`](EXPLANATION.md#div_16bitasm-lab-record-page-10) | 5345H ÷ 2356H (`DIV BX`) | AX = 0002H, DX = 089DH |
| [`block_transfer_8086.asm`](EXPLANATION.md#block_transfer_8086asm-lab-record-page-11) | Copy 5 bytes 2000H → 5000H (SI → DI) | 075A:5000 = 01 02 03 04 05 |
| [`block_transfer_reverse_8086.asm`](EXPLANATION.md#block_transfer_reverse_8086asm-lab-record-page-12) | Copy 5 bytes backwards (2004H → 5000H) | 5000 = 05 04 03 02 01 (reversed) |
| [`array_addition.asm`](EXPLANATION.md#array_additionasm-lab-record-page-13) | Sum of 5 bytes at 2000H | AX = 000FH, SI = 2005H |
| [`avg.asm`](EXPLANATION.md#avgasm-lab-record-page-14) | Average of 5 bytes at 2000H | AX = 0003H, BX = 0005H |
| [`average_array.asm`](EXPLANATION.md#average_arrayasm-lab-record-page-14) | Second copy of the `avg.asm` listing | same as `avg.asm` |

Notes:
- **MUL r8** → product in `AX`; **MUL r16** → 32-bit product in `DX:AX`.
- **DIV r16** → quotient in `AX`, remainder in `DX` (`DX` is the high word of the dividend). Both `div_8bit.asm` and `div_16bit.asm` execute `DIV BX`, so their results land in `AX` / `DX`.
- **DIV r8** (e.g. `DIV BL`) → quotient in `AL`, remainder in `AH` — `AH` must hold the high byte of the dividend (usually 0) before the divide, or the quotient is corrupted. `avg.asm` uses this form.
- `avg.asm` and `average_array.asm` are the same record program (page 14) kept under both names: the five bytes at 2000H are summed and divided by `BL`, which is loaded with `05H` *before* the loop, so AX = 0003H. See [`EXPLANATION.md`](EXPLANATION.md#avgasm-lab-record-page-14).

## 8051 Assembly (Keil A51)

| File | Description | Result |
|------|-------------|--------|
| [`alu_operations_8051.asm`](EXPLANATION.md#alu_operations_8051asm-lab-record-page-15) | ADD/SUB/MUL/DIV/AND/XOR/rotate-left on [40H] and [41H] | results at RAM 42H–4AH |
| [`move_data_ram.asm`](EXPLANATION.md#move_data_ramasm-lab-record-page-16-part-a) | Direct vs indirect addressing demo | RAM 40H–44H = 65H |
| [`block_transfer.asm`](EXPLANATION.md#block_transferasm-lab-record-page-16-part-b) | Copy 10 bytes 40H–49H → 50H–59H | block copied |
| [`count_ones_8051.asm`](EXPLANATION.md#count_ones_8051asm-lab-record-page-17-a) | Count 1-bits of the byte at 40H | R2 = 04H (for 96H) |
| [`count_zeros_ones_8051.asm`](EXPLANATION.md#count_zeros_ones_8051asm-lab-record-page-17-b) | Count 0-bits and 1-bits of [40H] | R2 = 03H (1's), R5 = 05H (0's) |
| [`clear_ram.asm`](EXPLANATION.md#clear_ramasm-lab-record-page-18-a) | Fill 16 locations 60H–6FH with 00H | RAM cleared |
| [`packed_bcd_to_ascii_8051.asm`](EXPLANATION.md#packed_bcd_to_ascii_8051asm-lab-record-page-18-b) | Packed BCD 29H → its two ASCII digits | R2 = 32H ('2'), R6 = 39H ('9') |
| [`factorial_8051.asm`](EXPLANATION.md#factorial_8051asm) | Factorial of the number at [25H] (input 05H) | [25H] = 78H (120) |

## ARM Assembly (Keil armasm)

| File | Description | Result |
|------|-------------|--------|
| [`add_subtract_arm.asm`](EXPLANATION.md#add_subtract_armasm-lab-record-page-31-program-1) | 0x22222222 ± 0x11111111 | R2 = 0x33333333, R3 = 0x11111111 |
| [`arm_add_registers.asm`](EXPLANATION.md#arm_add_registersasm-lab-record-page-31-program-1) | Second copy of the register add/subtract listing | R2 = 0x33333333, R3 = 0x11111111, XPSR = 0x21000000 |
| [`add_memory_arm.asm`](EXPLANATION.md#add_memory_armasm-lab-record-page-31-program-2) | Add two words from 0x20000000 and 0x20000010 | sum stored at 0x200000FF |
| [`block_copy_arm.asm`](EXPLANATION.md#block_copy_armasm-lab-record-page-32) | Copy 5 words 0x20000000 → 0x20000020 | block copied, R2 = 0 |

## 8051 Embedded C (Keil C51)

**Port and LED I/O**

| File | Description | Output |
|------|-------------|--------|
| [`led_blink.c`](EXPLANATION.md#led_blinkc-lab-record-page-23-a) | Single LED on P2.5 blinks (~1 s period) | 0.5 s ON / 0.5 s OFF |
| [`led_blink_port.c`](EXPLANATION.md#led_blink_portc-lab-record-page-23-b) | All 8 LEDs on P2 blink together | port-wide blink |
| [`led_blink_nibble.c`](EXPLANATION.md#led_blink_nibblec) | Upper / lower nibble of P2 alternate | 4-LED groups take turns |
| [`blink_port_p1.c`](EXPLANATION.md#blink_port_p1c) | All LEDs on P1 blink together | P1 alternates 00H / FFH |
| [`toggle_single_bit_p1.c`](EXPLANATION.md#toggle_single_bit_p1c) | Toggle only pin P1.0 | LED on P1.0 blinks |
| [`toggle_port_p1.c`](EXPLANATION.md#toggle_port_p1c-lab-record-page-19-b) | Toggle the whole P1 port with delay | P1 alternates 55H / AAH |
| [`toggle_alternate_p3.c`](EXPLANATION.md#toggle_alternate_p3c) | Alternate P3 between checkered patterns | P3 alternates 55H / AAH |
| [`port_output_ff.c`](EXPLANATION.md#port_output_ffc-lab-record-page-19-a) | Send 00–FF to port 1 | values 00–FF sent to P1 |
| [`port_value_select.c`](EXPLANATION.md#port_value_selectc-lab-record-page-20-a) | P1 < 100 → P2, else → P3 | P1 = 07H → P2 = 07H, P1 = FCH → P3 = FCH |
| [`port_switch_mirror.c`](EXPLANATION.md#port_switch_mirrorc) | Copy P0 to P1 or P2, selected by P0.7 | P0 byte mirrored to P1 / P2 |

**Switch input**

| File | Description | Output |
|------|-------------|--------|
| [`switch_led.c`](EXPLANATION.md#switch_ledc) | Switch on P1.5 controls LED on P2.5 | LED mirrors switch |
| [`switch_led_pair.c`](EXPLANATION.md#switch_led_pairc) | One switch on P1.0 drives two LEDs on P2.0/P2.1 | complementary LED states |
| [`switch_select_port_output.c`](EXPLANATION.md#switch_select_port_outputc) | Switch on P1.5 selects the output port | P0 = 55H (high) / P2 = AAH (low) |

**Seven-segment and keypad**

| File | Description | Output |
|------|-------------|--------|
| [`seven_segment_count.c`](EXPLANATION.md#seven_segment_countc) | Count 0–9 on seven-segment (common cathode) | 0…9 repeating |
| [`seven_segment_even_count.c`](EXPLANATION.md#seven_segment_even_countc) | Count even digits only | 0, 2, 4, 6, 8 repeating |
| [`keypad_7segment.c`](EXPLANATION.md#keypad_7segmentc) | Scan a 3x3 keypad (P1.0–P1.2 / P1.4–P1.6), show digit on P2 | pressed key 1–9 displayed |

**Timers and serial port**

| File | Description | Output |
|------|-------------|--------|
| [`timer0_square_wave.c`](EXPLANATION.md#timer0_square_wavec-lab-record-page-20-b) | 5 kHz square wave, Timer 0 mode 1 | half period ≈ 0.25 ms |
| [`timer1_square_wave.c`](EXPLANATION.md#timer1_square_wavec-lab-record-page-21-a) | 2500 Hz square wave, Timer 1 mode 2 | half period ≈ 0.2 ms |
| [`uart_transmit_a_4800.c`](EXPLANATION.md#uart_transmit_a_4800c-lab-record-page-21-b) | Transmit 'A' at 4800 baud, 8-N-1 | serial window shows AAAA… |
| [`uart_transmit_yes_9600.c`](EXPLANATION.md#uart_transmit_yes_9600c-lab-record-page-22) | Transmit 'YES' at 9600 baud, 8-N-1 | serial window shows YES YES… |

**Stepper, LCD, DAC and DC motor**

| File | Description | Output |
|------|-------------|--------|
| [`stepper_wave_drive.c`](EXPLANATION.md#stepper_wave_drivec-lab-record-page-25-wave-mode) | Stepper, wave drive (1 coil/step), direction from P3.1 | forward / reverse chase |
| [`stepper_full_step.c`](EXPLANATION.md#stepper_full_stepc-lab-record-page-25-full-mode) | Stepper, full-step drive (2 adjacent coils) | forward rotation |
| [`stepper_half_step.c`](EXPLANATION.md#stepper_half_stepc-lab-record-page-25-half-mode) | Stepper, half-step drive (8 steps/cycle) | smoother, double resolution |
| [`lcd_display.c`](EXPLANATION.md#lcd_displayc-lab-record-page-26) | 16x2 LCD text via P2 data bus, RS/EN on P3.0/P3.1 | "ECE-B" / "MPMC-LAB" |
| [`keypad_lcd.c`](EXPLANATION.md#keypad_lcdc-lab-record-pages-2829) | 4x3 keypad scanned on P1, keys shown on a 16x2 LCD | line 1 "Key Test:", line 2 pressed key |
| [`dac_square_wave.c`](EXPLANATION.md#dac_square_wavec-lab-record-page-27-a) | Square wave from 8-bit DAC on P1 | square 00H–FFH at the DAC output |
| [`dac_triangle_wave.c`](EXPLANATION.md#dac_triangle_wavec-lab-record-page-27-b) | Triangular wave from 8-bit DAC on P1 | rising ramp 00H–FEH (record's down-ramp never runs) |
| [`dac_sine_wave.c`](EXPLANATION.md#dac_sine_wavec-lab-record-page-27-c) | Sine wave from a lookup table on P1 | sine-like waveform at the DAC output |
| [`dac_ramp_wave.c`](EXPLANATION.md#dac_ramp_wavec) | Ramp / sawtooth wave from 8-bit DAC on P1 | repeating rising ramp |
| [`dc_motor_l293d.c`](EXPLANATION.md#dc_motor_l293dc-lab-record-page-30) | DC motor via L293D, IN1/IN2 on P2.0/P2.1 | CW 0.5 s → stop 0.2 s → CCW 0.5 s → stop, repeating |

Common building blocks:
- `delay()` — the standard Keil ~1 ms busy-wait loop (`1275` iterations at 12 MHz).
- LEDs and seven-segment displays on P2 are treated as **active-high** in the seven-segment programs and **active-low** in the LED/stepper programs (check the wiring comment in each file).

## Conventions used across all files

- Header comment block: program name, description, connections (where relevant).
- Every line carries an inline comment explaining the instruction.
- An `Output:` comment block at the bottom states the expected result and final register/memory state.

## License

Distributed under the [MIT License](LICENSE).
Contributions are expected to follow the [Code of Conduct](CODE_OF_CONDUCT.md).
