# Comfy Halo 3

A native Linux port of Halo 3 with a few QoL changes. 

A fork of [aaron-summers/halo-3](https://github.com/summers-aaron/halo-3) with a few QoL changes that I personally like that aren't slated to be merged upstream into the main release. 


List of divergences:
- FOV Slider
- Centered Crosshair toggle
- Resizable reticle
- Exit Game option in menu 
- Tweaking to bots balance 
- All armors unlocked
- Anything else I end up thinking of (will update list)

Releases currently only for Linux as that's what I use/test for. Can be built the same way as the upstream project for Windows or Android. 

Like the upstream project no proprietary game assets or Microsoft SDK files are included. You must bring your own retail Xbox 360 Halo 3 disc as an ISO, plus the optional Halo 3: ODST Disc 2 for DLC maps. 

The below build instructions follow from upstream. 


## Building from Source

### Container Build

The pinned container build uses `podman` or `docker` with Debian 11 glibc 2.31, LLVM/Clang/LLD 22, MinGW-w64, Odin, AppImage, Flatpak, and NSIS:

```bash
# Playable 0-stub 64-bit binaries
HALO3_DISC=/path/to/halo3-disc ./port/build/container/build.sh linux      # build-pc/lin64/probe/halo3_probe
HALO3_DISC=/path/to/halo3-disc ./port/build/container/build.sh windows    # build-pc/win64/probe/halo3_probe.exe

# Release packages under build-pc/dist/
HALO3_DISC=/path/to/halo3-disc ./port/build/container/build.sh appimage
HALO3_DISC=/path/to/halo3-disc ./port/build/container/build.sh flatpak
HALO3_DISC=/path/to/halo3-disc ./port/build/container/build.sh windows-exe
HALO3_DISC=/path/to/halo3-disc ./port/build/container/build.sh windows-zip
HALO3_DISC=/path/to/halo3-disc ./port/build/container/build.sh release    # all desktop packages
```

Pass `CLEAN=1` for a fresh rebuild. Run Linux and Windows container builds sequentially, not concurrently.

### Native Build & Shader Packs

Native Linux builds require `clang`, `lld`, `cmake`, `ninja`, `odin`, `gawk`, Python 3.9+ with `Pillow` and `fontTools`, `inkscape`, and `mingw-w64` for Windows cross-builds:

```bash
# Linux 64-bit binary -> tmp/probe64/halo3_probe
cmake -S port/build -B build-pc/lin64 -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=port/build/toolchains/x86_64-linux-gnu.cmake \
  -DHALO3_RETAIL_PE=/path/to/default.pe
ninja -C build-pc/lin64
bash port/app/link_linux.sh

# Windows 64-bit binary -> build-pc/win64/probe/halo3_probe.exe
cmake -S port/build -B build-pc/win64 -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=port/build/toolchains/x86_64-windows-msvc.cmake \
  -DHALO3_RETAIL_PE=/path/to/default.pe
ninja -C build-pc/win64
bash port/app/link_windows.sh

# Shader pack from your retail disc
odin build port/tools/shaderpack -o:speed -out:build-pc/shaderpack
build-pc/shaderpack --xenos --xenos-abi 5 --all --executable /path/to/default.pe \
  --maps-dir /path/to/maps --out halo3_shaders_xenos.pack
```

Android and macOS cross-toolchains live in `port/build/toolchains/` with packaging scripts in `port/packaging/android/` and `port/packaging/macos/`.

## Repository Layout

| Path | Description |
|---|---|
| `source/` | Halo 3 Blam! engine and game C++ source (`.h` and `.cpp` organized by subsystem) |
| `third_party/` | Middleware and console libraries (`havok`, `bink`, `zlib`, `recastnavigation`, `xdk`) |
| `port/app/` | Playable 0-stub linkers, PC title features (mouse UI, high-Hz interpolation, bots, Guide, HD logos), and menu assets |
| `port/sdk/` | Clean-room Xbox 360 SDK replacement: Vulkan/Metal, audio, Bink, input, kernel, networking, VMX, XAM, XHV |
| `port/data/` | Load-time `.map` endian swapper, texture untiler/transcoder, and HD fonts |
| `port/shaders/` | Shader pack loader and Xenos SPIR-V ABI header |
| `port/build/` | CMake/Ninja build, cross-toolchains, stage-1 linker, retail PE symbol tables (`symbols/`), and container build script |
| `port/packaging/` | Desktop launchers, AppImage/Flatpak/NSIS packaging, Android APK, and macOS bundle scripts |
| `port/tools/` | Build and packaging tools: `shaderpack`, `xenos_spirv`, `xex2pe`, `xiso`, `extract-odst-dlc`, `stubgen`, `datagen`, `png2ico` |
| `recomplauncher.json` | RecompLauncher integration manifest |
