# Upstream Divergences

This file tracks the changes in Comfy Halo 3 that differ from upstream
`summers-aaron/halo-3`. Use it when syncing the fork to keep these changes.

## Current upstream baseline

- Upstream version: **v0.11.4**
- Fork release: **v0.11.4-comfy.2**
- Upstream remote: `upstream` (`git@github.com:summers-aaron/halo-3.git`)
- Base commit: `fd01065` (`Release v0.11.3`, 2026-12-11)
- Note: the local upstream tags `v0.11.4` through `v0.13.2` all point to
  `fd01065`.

## Fork divergences

### Bundled Performance shader pack

- Release: `v0.11.4-comfy.2`
- Files:
  - `port/packaging/launcher_linux.c`
  - `port/packaging/launcher_windows.c`
  - `port/packaging/android/assets/pipeline_keys.v2.659e4e0d.bin`
  - `port/packaging/android/assets/menu_pipeline_keys.v2.659e4e0d.bin`
  - Release input (not tracked): `tmp/work/performance-shaders/halo3_shaders_performance.pack`
- What changed: the release bundles the upstream v0.11.4 v2 Performance shader
  pack (43,552 shaders, 452 modules, 10,392 retail microcode entries, table
  CRC `659e4e0d`) instead of the v3 ABI 5 Xenos pack that `v0.11.4-comfy.1`
  shipped. `bundled_performance_pack()` checks `SHADER_PACK_VERSION` (v2)
  again in both launchers.
- Why: the v3 Xenos pack forced translated Xbox 360 shaders on every GPU. On
  Steam Deck (Mesa/RADV) the HUD did not draw. Upstream uses the v2 Performance
  pack by default.
- Sync action: keep the v2 Performance pack as the release build input and keep
  the v2 check in `bundled_performance_pack()`. Keep Original/Xbox 360 shaders
  as the separate managed pack compiled from the disc.

### Fork release installer target

- Release: `v0.11.4-comfy.2`
- Files: `port/packaging/install-linux.sh`
- What changed: the Linux installer downloads releases from
  `lflo5727/Comfy-Halo3` instead of upstream `summers-aaron/halo-3`.
- Sync action: keep the fork release URLs so the installer does not fetch an
  upstream build.

### Fork README and upstream link

- Commits: `6b9c2d0`, `02f22e7`
- Files: `README.md`
- What changed: fork description, divergence list, shortened build notes, and
  fixed upstream repository link.
- Sync action: keep the fork introduction and divergence list; merge upstream
  documentation changes around it.

### FOV, centered crosshair, and reticle scale

- Commit: `ebc26c1`
- Settings:
  - `fov` / `HALO3_FOV`: stock or 80-120
  - `viewmodel_fov` / `HALO3_VIEWMODEL_FOV`: stock or 60-120
  - `center_crosshair` / `HALO3_CENTER_CROSSHAIR`: off or on
  - `reticle_scale` / `HALO3_RETICLE_SCALE`: 50-200 percent
- Files:
  - `port/sdk/runtime/port_config.c`
  - `port/sdk/runtime/port_config.h`
  - `port/sdk/runtime/start_menu_settings.c`
  - `port/sdk/runtime/port_l10n.c`
  - `port/sdk/runtime/port_l10n.h`
  - `source/interface/first_person_weapons.cpp`
  - `source/interface/first_person_weapons.h`
  - `source/interface/chud/chud_draw.cpp`
  - `source/camera/first_person_camera.cpp`
  - `source/render/render_cameras.cpp`
  - `source/render/views/render_player_view.cpp`
- Sync action: keep the four settings, their menu rows, and the camera,
  viewmodel, and CHUD changes.

### Exit Game main menu option

- Commit: `ebc26c1`
- Files:
  - `source/interface/gui_screens/main_menu/gui_screen_main_menu.cpp`
  - `source/interface/gui_screens/main_menu/gui_screen_main_menu.h`
- What changed: adds an EXIT row to the retail main menu. It flushes pending
  work and exits the process.
- Sync action: keep the extra menu row and its handler.

### Automatic update checks removed

- Commit: `ebc26c1`
- Deleted files:
  - `port/sdk/online/update_check.c`
  - `port/sdk/online/update_check.h`
  - `port/packaging/update-windows.ps1`
- Modified files:
  - `port/packaging/AppRun`
  - `port/packaging/launcher_linux.c`
  - `port/packaging/launcher_windows.c`
  - `port/app/features/guide_ingame_ui.cpp`
  - `port/app/features/invite_lobby.cpp`
  - `port/sdk/xam/guide_ingame.c`
  - `port/sdk/xam/guide_ingame.h`
  - `port/sdk/include/port_release_notes.h`
  - `port/build/container/build.sh`
  - `recomplauncher.json`
- What changed: removes the update checker, update toast, update UI in the
  launchers and AppRun, and the update script in release packaging.
- Sync action: keep the update-system removal. If upstream changed launcher or
  packaging files, port its fixes while leaving the update hooks out.

### Build fixes

- Commit: `ebc26c1`
- Files:
  - `port/tools/shaderpack/main.odin`: find `dxc` from `PATH` instead of one
    hard-coded home path.
  - `port/sdk/audio/waves_bypass.c`: mark write-only allocator pointers as
    unused.
- Sync action: keep both fixes if upstream does not have them.

### Bot balance changes

- Commits: `79e46ab`, `ea61691`
- Files:
  - `port/sdk/bots/aim.h`
  - `port/app/features/mp_bots.cpp`
- What changed: adjusts bot aim tracking, angular error, and fire tolerance.
  Keep the final values from `ea61691`.
- Sync action: preserve the final bot values when upstream changes bot aiming.

### Bot armor sets and player unlock-all

- Commit: `c720609`
- Files:
  - `port/app/features/bot_common.h`
  - `port/app/features/bot_lobby.cpp`
  - `port/app/features/mp_bots.cpp`
  - `source/interface/c_player_profile.cpp`
  - `README.md`
- What changed:
  - Adds `bot_apply_armor_set`, which gives each bot ID one complete matching
    set of helmet, shoulders, and body.
  - Uses the helper in both the lobby bot path and the fallback bot path.
  - Makes `c_player_profile_unlock_all_hidden_unlockables()` always return
    true so the player has all armor unlocked.
- Sync action: keep the shared armor helper, both bot paths, and the unlock-all
  override.

## Branch note

`feat_fov-crosshair-qol` has the same tree as commit `ebc26c1` and no unique
changes. All of its work is already on `master`.

## Sync checklist

1. Fetch upstream and tags: `git fetch upstream --tags --prune`.
2. Check the fork commits: `git log --oneline upstream/master..master`.
3. Merge or rebase onto `upstream/master`. Resolve conflicts using the sections
   above.
4. Confirm the deleted update files are still absent.
5. Confirm the FOV, crosshair, reticle, exit option, bot balance, bot armor,
   and unlock-all changes are still present.
6. Build with `ninja -C build-pc/linux` and relink with
   `PROBE64_BUILD="$PWD/build-pc/linux" PROBE64_OUT="$PWD/tmp/probe64" bash port/app/link_linux.sh`.

After each sync, update the baseline version and commit in this file.
