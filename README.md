# FNIRSI HS-02A — stock firmware research

[По-русски](docs/RU.md) · [Findings](docs/analysis.md) · [IronOS discussion](https://github.com/Ralim/IronOS/issues/2173)

## HS-02A returns to BOOTLOADER after a stock update

**Owner report · one HS-02A.** The screen showed “Updating firmware!” and the iron restarted, but the bootloader's ready-to-update screen appeared again instead of the application. The same iron could still be restored with V1.8.

| Stock application or test copy | File size (bytes) | Observed result |
| --- | ---: | --- |
| `APP_HS_02A_V1.8_250217.bin` | 71,968 | Restored and booted |
| `APP_HS_02A_V2.1.1_260112.bin` | 71,724 | Returned to BOOTLOADER |
| `APP_HS_02A_V2.2.4_261105.bin` | 71,740 | Returned to BOOTLOADER |
| `APP_HS_02A_V224_261105.bin` (EXP1) | 71,968 | Booted, version menu showed V2.2.4 |

EXP1 retained all 71,740 original bytes, including the header, and added 228 zero bytes at the end. The filename also changed from 28 to 26 characters including the extension. **The cause is unresolved.** Neither change was tested in isolation. This observation does not establish a required size or alignment. Do not truncate other images or change header lengths to match this example.

If you have already seen this, please [share your observations in Issues](https://github.com/Rashen2001/FNIRSI-HS02A-Reverse-Engineering/issues). Include the exact model, bootloader version if visible, OS, copy method, filename, size or SHA-256, and the screen shown after restart. No repeat flashing is needed. [IronOS discussion](https://github.com/Ralim/IronOS/issues/2173#issuecomment-7847202684) · [Technical notes](docs/analysis.md) · [Read-only hash inspector](tools/inspect_hs02a.py)

### Возврат в загрузчик после обновления HS-02A

На моём HS-02A после сообщения «Updating firmware!» и перезапуска снова появлялся экран готовности к обновлению. Это повторилось с заводскими V2.1.1 и V2.2.4. Версия V1.8 восстанавливалась и запускалась.

В экспериментальной копии V2.2.4 (EXP1) к концу файла добавили 228 нулевых байт и сократили имя с 28 до 26 символов. Исходные 71 740 байт, включая заголовок и код, остались без изменений. Паяльник запустился, в меню отображалась V2.2.4.

**Причина пока не установлена.** Оба изменения внесены одновременно. Размер 71 968 байт не следует считать универсальным требованием. Не обрезайте другие прошивки и не меняйте длину в заголовке по этому примеру.

Если вы уже сталкивались с таким поведением, [напишите в Issues](https://github.com/Rashen2001/FNIRSI-HS02A-Reverse-Engineering/issues). Укажите модель, версию загрузчика, если она видна, ОС, способ копирования, точное имя файла, размер или SHA-256 и результат перезапуска. Повторять прошивку для отчёта не нужно.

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
