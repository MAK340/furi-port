# Building

The scripts were written for one Windows PC and expect the project in `%USERPROFILE%\projects\furi-android-port`. They are here as a record and need setting up on a new machine.

## You need

- Unity 2020.3.26f1 with Android Build Support. This exact version must match Furi's.
- Android NDK r19, SDK build-tools 30.0.2, JDK 8
- HybridCLR 8.15.0 for Unity 2020: `hybridclr` v8.15.0, `il2cpp_plus` v2020-8.15.0, `hybridclr_unity` v8.15.0
- Mono.Cecil 0.11.4, built against Unity's own mscorlib
- Wwise 2021.1.6 Unity integration (Android arm64)
- Your own copy of Furi. The build compiles against its assemblies, but none of them go into the app.

None of the engine, Wwise or Furi files are in this repository.

## Order

1. **Converter** (`converter/`, `third_party/`): `scripts/build-converter.ps1` makes `libfuriconv.so`.
2. **Port code** (`port/`): `scripts/build-port.sh` makes `FuriPort.dll`, plus a test version with `FuriDebug` and `FuriTour`.
3. **Runtime** (`engine/`): apply `Runtime.cpp.patch` to il2cpp_plus, add `FuriBoot.cpp` next to HybridCLR, generate `MethodBridge.cpp` with `MethodBridgeGen.cs`, then run `scripts/link.ps1` and `scripts/build-runtime.ps1`. This makes `libil2cpp.so`. It is only needed when `tool/` or `engine/` changes.
4. **Shell** (`unity/`, `launcher/`): copy the launcher files to `Assets/Plugins/Android`, then run `ShellBuild.Run` in Unity. The free Unity licence doesn't allow batch mode, so the editor opens for about a minute.
5. **Package:** `scripts/package.py` puts it all together and applies the fix for CVE-2025-59489.
6. **Sign:** `scripts/sign.ps1` uses a private key kept outside the project. Never commit it. Losing it means nobody can update without reinstalling.
7. **Check:** `scripts/check.py` compares the finished app with the PC game and lists any identical file. Only standard Unity and Mono files should appear.

## Good to know

- Give a file a new number in `FuriLauncher.ver()` when its conversion changes, so an update redoes only that file.
- `package.py` sets a new `buildDate` each time. Without it Unity keeps old metadata and crashes at start.
- `FuriTrim.cs` skips full-screen effects while they have nothing to show. Phones pay a lot for each full-screen copy.
- `shader.cpp` changes two effects for speed: the volume fog takes fewer noise samples where it is nearly invisible, and distortion effects share one screen copy.
- `convert.cpp` points Furi's empty slot for Android's video shader at the one in the app's engine files. Build the shell with video shaders set to "Always include" (`ShellBuild.cs` does this).
- Half-precision shaders were tried and made no measurable difference on Mali-G52.

## Updates from the launcher
- `FuriUpdate.java` reads this repository's releases page (`assets/update.txt`, written by `package.py`) once a day and from the **Updates** button. It needs releases that can be seen without signing in.
- A release needs a tag such as `v0.1.2`, one `.apk`, and a higher `bundleVersion` and `bundleVersionCode` in `ShellBuild.cs`.
- A download is installed only if its size and SHA-256 match, it is this app, its version is higher, and it is signed with the same key.
- To test without a release, give `package.py` a fifth argument with another address (`file://` works).
