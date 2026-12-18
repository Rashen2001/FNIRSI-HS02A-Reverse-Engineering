# Evidence and open questions

## Application containers

Little-endian, 16-byte prefix, lowercase bin followed by NUL, 32-bit field at +4, remaining eight header bytes zero. The field is not the complete file or payload size. Hashes in tools/inspect_hs02a.py. Reset vector includes Thumb bit.

| Image | Bytes | Field +4 | Bytes beyond field + 16 | MSP | Reset |
|---|---:|---:|---:|---|---|
| 1.8 250217 | 71968 | 71824 | 128 | 20001E90 | 080059E9 |
| 2.1.1 260112 | 71724 | 71696 | 12 | 20001EA0 | 080059E9 |
| 2.2.4 261105 | 71740 | 71712 | 12 | 20001EB0 | 080059E9 |

For V2.2.4 import the bytes after offset 16 as ARM Cortex-M Thumb little-endian at 0x08005800. File offset = address - 0x080057F0. The scatter-load table at file +0x117B4 points to 104 initialized bytes at +0x117D4 for RAM 0x20000000. The three double values 2.38, 0.81, 0.28 begin at +0x117EC. Same initial values in all three images; identical code is not implied.

## Possible discontinuity in the stock ADC curve

0x080073F0 selects ADC channel 2. The three settings at 0x200004B0 + {88,92,96} (decimal offsets) are read as low halfwords. The apparent defaults written at 0x0800E79E are 32768. Subtracting 32545, 32375 and 32196 yields knots 223, 393 and 572. These are inferred defaults, not a readout of any particular iron.

At 0x08007458 the comparison is between the sample and the middle knot. BHS at 0x0800745A jumps to 0x08007488. BLS there uses the same flags. Equality takes the branch to 0x080074A0, selecting the upper segment even though the sample is below the third knot. The signed numerator is converted via the routine at 0x0800F8BE.

| Raw ADC | Literal branch °C | Continuous interpolation °C |
|---:|---:|---:|
|392|239.4118|239.4118|
|393|249.5960|240.0000|
|394|240.5587|240.5587|

These are intermediate numbers before averaging, compensation and UI processing. A single exceptional sample among 40 adds about 0.24 °C to the mean. Repeated identical samples have a larger effect. This does not establish a real-world overshoot or explain another firmware's calibration reports.

## Other relevant locations, V2.2.4 only

| Address | Interpretation |
|---|---|
| 0x080096CC | ADC conversion helper. Direct calls at 0x080073FA (2) and 0x08006A8C (9). No current channel established. |
| 0x08006A90 | VBUS estimate: ADC × 3.3 × 11 / 4096. |
| 0x080074DE | Ring buffer, float sum, 40 readings. No conversion of samples to milliseconds inferred. |
| 0x08009908 | Sampling and control dispatch. ADC > 4000 sets a flag. Complete fault logic unverified. |
| 0x08009FA0 | Profile choice and control calculation. |
| 0x0800A0A4–0x0800A122 | Error differences and weighted sum. No previous command addition apparent within this branch. Do not infer the intent of the designer or assume changing to += is correct. |
| 0x0800A168–0x0800A2BA | Numeric cap, conditional startup limiter, saturation and conversion. A setting of 65 in the 20 V profile gives floor(65×275/400)=44. The command is not a measured wattage. |
| 0x0800A410, 0x08006E5C | Timer write path. PWM frequency and actual energy delivered are not established here. |
| 0x0800A83A | Numeric adjustment toward target. Not the same as sensor calibration. |
| 0x080088D2, 0x080088DC | Roll flag at 0x20000520. Zero selects direct drawing at 0x08008918. |

The C model accepts a supplied correction, prior display value and optional start flag. It assumes one normal regulation step per input triple. It uses a zeroed history and omits timer phase, menus, sleep, units, persisted state and fault sequencing. The 9–20.1 V replay guard allows ADC rounding at 20 V; it is an analysis choice, not a decoded hardware threshold. Floating-point equality and model output have not been compared against an MCU trace.

## Update observation (one HS-02A)

The owner could restore V1.8, but the stock V2.1.1 and V2.2.4 files returned to the loader. A copy of the exact V2.2.4 above, with 228 zero bytes appended and named APP_HS_02A_V224_261105.bin, booted and showed V2.2.4. The first 71740 bytes, including the header, were unchanged. Both filename and file size changed. Host write order, bootloader version and reproducibility are unknown. No universal padding rule, loader bug or checksum requirement follows from this result. Do not truncate other images. A public dump belonged to a different device.

## Related work

* https://github.com/Ralim/IronOS/issues/2173
* https://github.com/Ralim/IronOS/discussions/1935
* https://github.com/bugparty/IronOS
* https://www.fnirsi.com/products/hs-02
