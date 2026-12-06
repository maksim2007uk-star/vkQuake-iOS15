# vkQuake for iOS 15 (iOS 15.0 – 15.8.8+)

Backport of **vkQuake** for legacy 64-bit iPhone & iPad devices running **iOS 15** (tested on **iOS 15.8.8**).

Built on [Novum/vkQuake](https://github.com/Novum/vkQuake) (Vulkan engine running natively on Metal via MoltenVK) and forked from ([rebelancap/vkQuake-ios](https://github.com/rebelancap/vkQuake-ios)).

---

## What's changed in this fork

- Lowered the iOS deployment target from iOS 16.0 to **iOS 15.0** across `project.yml`, engine flags, and static dependencies (`SDL3`, `libogg`, `libvorbis`, `libvkquake`).
- Added a **GitHub Actions** workflow (`.github/workflows/build-ios15.yml`) that builds a ready-to-install unsigned `.ipa` on cloud macOS runners — **no local Mac or Xcode required**.

---

## Requirements

- iPhone or iPad running **iOS 15.0+** (tested on **iOS 15.8.8**)
- A sideloading tool: **TrollStore** (recommended for iOS 15.8.x), **SideStore**, **AltStore**, or **Sideloadly**
- Your own **Quake** game files (no copyrighted game content is included)

---

## Install

1. Download `vkQuake-iOS15-unsigned.ipa` from [Releases](../../releases) (or from the **Artifacts** section of a completed **Actions** run).
2. Install the `.ipa` using **TrollStore**, **SideStore**, **AltStore**, or **Sideloadly**.
3. Copy your Quake files into **Files → On My iPhone / iPad → vkQuake** (or pick the folder on first launch):
   - **Quake (2021 re-release)** (Steam/GOG) — copy the `rerelease` folder (`id1` + `QuakeEX.kpf`), or
   - **Original Quake** — copy `id1/` containing `pak0.pak` and `pak1.pak`.
4. Classic mission packs (`hipnotic`, `rogue`) and QuakeC mods (e.g. `ad` for *Arcane Dimensions*) work by placing each mod in its own folder inside the app's directory.

---

## Features

- Full single-player campaign, mission packs, and Quake 2021 re-release episodes
- QuakeC mods support via the in-game Mods menu
- Ogg Vorbis music & full sound
- Customizable on-screen touch controls, gyro aim, and hardware game controller support
- LAN & internet multiplayer with live-ping server browser
