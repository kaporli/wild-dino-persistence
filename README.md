# Wild Dino Persistence

[![Windows build](https://github.com/kaporli/wild-dino-persistence/actions/workflows/build.yml/badge.svg)](https://github.com/kaporli/wild-dino-persistence/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/kaporli/wild-dino-persistence)](https://github.com/kaporli/wild-dino-persistence/releases/latest)
[![License](https://img.shields.io/badge/license-MIT-blue)](LICENSE)

A server-side C++ plugin for **ARK: Survival Ascended** that protects wild creatures from one specific despawn check when they wake from stasis outside their original spawn volume. Players need no download.

[Download the plugin](https://github.com/kaporli/wild-dino-persistence/releases/latest) · [Read the experiment](docs/experiment.md) · [Report a problem](https://github.com/kaporli/wild-dino-persistence/issues/new/choose)

## Why it exists

A wild level 140 Ceratosaurus survived in a dedicated server save for hours, then disappeared when a player returned. A save comparison showed many nearby land creatures vanished in the same window. Restoring the save revealed the Ceratosaurus had wandered into a neighboring NPC volume.

In a controlled replay, **99 of 100** animals known to be outside their original volume disappeared after 3,700 simulated seconds in the untreated group. All 199 animals still inside their original volume survived in that group. After restoring the save and loading the release DLL, all 962 animals in the full replay survived the same long wake-up test.

The replay called the native wake function with simulated elapsed time. Natural long-idle logins and long-term population effects still need field reports.

## Install

Tested on **ASA 101.26 · The Island · AsaApi 2.11 · Windows x64 server under Proton**. Other builds are unverified. This plugin requires a host that allows native server plugins. The ARK DevKit is unnecessary.

1. Back up your world and configuration. Verify [AsaApi 2.11](https://github.com/ArkServerApi/AsaApi/releases/tag/2.11) starts on a disposable copy of your server.
2. Stop the server. Download the plugin ZIP from [Releases](https://github.com/kaporli/wild-dino-persistence/releases/latest) and compare its SHA-256 with the published checksum.
3. Extract the **WildDinoPersistence** folder into `ShooterGame/Binaries/Win64/ArkApi/Plugins/`. Check that the folder contains `WildDinoPersistence.dll` and `PluginInfo.json` directly.
4. Start through AsaApi. Look for `installed_3600_to_2592000` followed by `ready` in `ShooterGame/Binaries/Win64/logs/WildDinoPersistence.log`.

To uninstall, stop the server, move the plugin folder outside the Plugins directory, then restart. The plugin writes no custom save data. Recheck compatibility on a clone after each server or API update. The public package contains no launcher or automatic version guard.

## How it works

The [wake hook](src/WildDinoPersistence.cpp) wraps `APrimalDinoCharacter.Unstasis()` on the game thread. It temporarily changes `OutsideOriginalNPCVolumeStasisDestroyInterval` from **one hour to 30 days** for eligible creatures. ARK still evaluates volume membership and runs its original wake function. A scoped guard restores the previous value when that call returns.

- The hook checks stasis state, elapsed time, team, tame status, boss status, life state and the automatic destruction flag. Classes with custom intervals such as 1,200 seconds are skipped.
- Sparse class data is shared. Other readers of that class can see the temporary value during the call. Test alongside any plugin that changes the same field.
- Predation, wipes, other despawn paths and stasis beyond 30 days can still remove animals. More surviving wanderers may change local population and replacement rates.
- Log samples contain cumulative wake calls, interval extensions and lookup errors. An extension counts an eligible call, even if the animal would have survived anyway.

## Build and contribute

Use Windows x64, Git, PowerShell 7 and Visual Studio 2022 with Desktop development with C++ and a Windows SDK. Run from the repository root.

```powershell
pwsh -File ./build.ps1
```

The script fetches pinned AsaApi and fmt sources, verifies the AsaApi release archive, builds `out/WildDinoPersistence.dll`, checks both plugin exports and runs native tests against a minimal API stand-in. Only the DLL and the root plugin manifest belong in the plugin folder.

See [CONTRIBUTING.md](CONTRIBUTING.md) for the release checks and compatibility report format. [MIT license](LICENSE) · [Third-party notices](THIRD_PARTY_NOTICES.txt). Independent community project.
