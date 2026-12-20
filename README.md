# Clack

Lightweight mechanical keyboard sound simulator for Linux, written in C17 with `evdev` and [miniaudio](https://github.com/mackron/miniaudio).

> **Note:** Early work in progress.

## Requirements

- Linux with `evdev` (`/dev/input/event*`)
- C17 compiler (`gcc` or `clang`)
- CMake >= 3.20
- `rpmbuild` (optional, for RPM packaging)

## Build

### Local build (Debug)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Or using CMake presets:

```bash
cmake --preset debug
cmake --build --preset debug
```

### Local install (`~/.local`)

```bash
cmake --preset install
cmake --build --preset install
cmake --install build-install
```

To uninstall:

```bash
xargs rm -f < build-install/install_manifest.txt
```

### Build RPM package (Release)

```bash
cmake -S . -B build-rpm -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_BUILD_TYPE=Release
cmake --build build-rpm
cpack --config build-rpm/CPackConfig.cmake -B build-rpm
```

## Notes

- **Input permissions:** Reading `/dev/input/event*` requires access to the `input` group (e.g. `sudo usermod -aG input $USER`, then re-login) or running with `sudo`.
- **Sound assets path:** Clack looks for sound packs in `$CLACK_DATA_DIR`, then `./assets`, then the installed data directory.

## Credits

- Audio engine: [miniaudio](https://github.com/mackron/miniaudio)
- Sound packs in `assets/`: [Monkeytype](https://github.com/monkeytypegame/monkeytype)

## License

[MIT](LICENSE)
