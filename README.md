# SkytechX Nova

SkytechX Nova is a free planetarium and sky charting program for Windows. It shows stars from large catalogues (Tycho-2, UCAC4/5, URAT1, NOMAD, USNO-B1, PPMXL, GSC), deep-sky objects, Solar System bodies, comets, asteroids, satellites, HiPS surveys and VO catalogues. It can also control telescopes.

## Origin

SkytechX Nova is a **fork of [SkytechX](https://github.com/PavelMr/skytechx)**, which Pavel Mráz developed from 2013 to 2018 (<http://www.skytechx.eu>). The original project is no longer maintained. SkytechX Nova continues its development under the same license.

SkytechX Nova is an independent project and is not affiliated with the original author.

SkytechX Nova author and maintainer: Martin Mančuška <martin@martin-in.space>. See [AUTHORS.md](AUTHORS.md).

### Changes compared to the original SkytechX
- Ported from Qt 5 to **Qt 6**
- New name, version numbering (starting at 0.1.0) and a separate user data folder. Data of an existing SkytechX installation is imported on the first start.

See [release.txt](release.txt) for details.

## License

SkytechX Nova is free software, licensed under the **GNU General Public License v3 or later**. See [COPYING](COPYING) for the full text.

Some source files of the original SkytechX are licensed under *GPL v2 or later*. Their license notices are kept unchanged. The program as a whole is distributed under GPL v3 or later.

```
Copyright (C) 2013-2018 Pavel Mráz (original SkytechX)
Copyright (C) 2026 SkytechX Nova contributors
```

Third-party code included in the source tree (for example libsgp4, VSOP87, ELP2000, DE404 and JPL ephemeris readers) is distributed under its own license terms as stated in the respective files.

## Building

Requirements:
- Qt **6** (modules core, gui, widgets, network, xml, sql, printsupport, multimedia, charts, qml; optionally linguisttools)
- CMake 3.21 or newer, Ninja (recommended)
- MSVC 2022 (x64) or another C++17 compiler with OpenMP

From a Visual Studio x64 developer command prompt:

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.x.x/msvc2022_64
cmake --build build
cmake --build build --target deploy      (runs windeployqt next to the executable)
```

The project can also be opened directly in Qt Creator, Visual Studio or VS Code (`CMakeLists.txt`).

CMake options:
- `SKYTECH_BUILD_PLUGINS` (ON): builds the SAC deep-sky catalogue plugin (`sac_x64.dll`). Copy it to `data/plugins/dso/`.
- `SKYTECH_BUILD_ASCOM` (OFF): ASCOM telescope plugin, needs the Qt ActiveQt module.
- `SKYTECH_BUILD_RADIOTEL_TEST` (OFF): radio telescope test tool, needs the Qt SerialPort module.

Translations: `lupdate.bat [build-dir]`, or the targets `update_translations` (runs lupdate on `language/english.ts`, `language/cesky.ts` and `language/slovensky.ts`) and `release_translations_in_tree` (regenerates the `.qm` files in `language/`). The program loads the `.qm` files at run time from the `languages` folder next to the `bin` folder (`cmake --install` puts them there).

At startup the program reads its catalogues from `./data` relative to the working directory.

## User data

Profiles, locations, drawings and downloaded catalogues are stored in
`%LOCALAPPDATA%\SkytechXNova\SkytechXNova`. On the first start, data from an existing SkytechX installation (`%LOCALAPPDATA%\PMR\SkytechX_beta` or `%LOCALAPPDATA%\PMR\SkytechX`) is copied there together with its settings. The original installation is not modified.
