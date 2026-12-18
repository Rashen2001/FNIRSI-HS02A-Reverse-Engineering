# FNIRSI HS-02A — stock firmware research

[По-русски](docs/RU.md) · [Findings](docs/analysis.md) · [IronOS discussion](https://github.com/Ralim/IronOS/issues/2173)

Independent C11 reconstruction of selected stock V2.2.4 routines, plus a read-only image inspector and a separate browser experiment. AI-assisted analysis based on three application files and an owner's observations. No vendor source, firmware binaries, device dumps, artwork or IronOS code are included.

**Host-side research only.** This builds a command-line replay program, not a flashable image. No startup code, peripheral initialization, complete fault handling, display driver, scheduler, USB loader or hardware protection is supplied. Never route the replay output to a heater. For existing device firmware source see [bugparty/IronOS](https://github.com/bugparty/IronOS). This project is independent.

## Reproduction

On a computer with Make, a C11 compiler and Python 3.8+:

```sh
make test
printf '392 2257 350\n393 2257 350\n394 2257 350\n' | ./replay
python3 tools/inspect_hs02a.py /path/to/APP_HS_02A_V2.2.4_261105.bin
```

Alternatively compile with `cc -std=c11 -Isrc src/hs02a.c src/replay.c -lm -o replay`. Input is plain whitespace-separated integer triples: tip ADC, VBUS ADC, setpoint in Celsius, one triple per sample. No header. Output CSV includes the **unfiltered** curve result in raw_c. The first 39 filtered samples include the assumed zero-initialized history. Sample index has no assumed duration. Use a separate process for a fresh state. Input should be trusted local test data.

The Python script has no dependencies. It identifies exact images by SHA-256, prints the vector pair and initialized doubles, and checks two Thumb branches in the matching V2.2.4. It does not modify files. Unknown hashes receive basic container inspection only.

## Where to start

* `src/hs02a.c` — temperature conversion, 40-sample average, numeric display adjustment, profile and command arithmetic. Function names are inferred.
* `tests/test.c` — default calibration, branch boundaries, limits and steady-state examples. Tests check the interpretation, not equivalence to hardware.
* `experiments/HS02A_Power_5V.html` — separate offline simulator (Russian interface). Open locally in a browser. Its adaptive controller and 5 V mode are proposals, not findings about stock operation. The manufacturer specifies 9–20 V. No real-device support for 5 V is claimed.
* `docs/analysis.md` — addresses, assumptions, unknowns, and one owner's update workaround.

Please share corrections with image SHA-256, board revision if known, and measurement method. Do not post raw device dumps or identifiers. A useful contribution is an independent check of the branch at 0x08007488. No device modification is needed for the static checks.

## License

MIT for original contributions in this repository. No rights to third-party firmware or trademarks are granted.
