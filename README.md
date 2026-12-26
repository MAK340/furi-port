# Furi Port

An unofficial, fan-made app that plays the PC version of **Furi** on 64-bit Android phones, tablets and handhelds.

**It contains none of the game's files.** Players add the Furi folder they own on Steam; the app converts it on the device and runs it. It is not made or endorsed by The Game Bakers.

This is an early test version. So far it has only been tested on an Anbernic RG Rotate (Unisoc T618, Mali-G52, Android 12).

## Playing

1. Install the app from [Releases](../../releases).
2. On a PC with Furi (Steam version 1.7.224s): right-click the game, then **Manage > Browse local files**.
3. Copy the whole folder to the device, for example to Download or the SD card (about 2.5 GB).
4. Open the app and press **Convert and play**. This happens once and needs about 1.5 GB more. It took about 4 minutes on the RG Rotate.

The launcher's **Updates** button installs newer versions.

It plays with a gamepad, built-in handheld controls or the touch screen. Testers: see [docs/TESTING.md](docs/TESTING.md).

## How it works

| Step | Where |
|---|---|
| Finds and checks the player's Furi folder, shows progress, collects test reports | `launcher/` |
| Converts textures to ASTC, shaders to OpenGL ES 3 and start-up files to Android | `converter/` |
| Applies the Android changes to the player's own copy of the game code | `tool/FuriTool.cs` |
| Runs that code inside a 64-bit Unity player, through HybridCLR | `engine/` |
| Touch controls, pads, screen shapes, grass, skipped idle effects | `port/` |

More in [docs/BUILDING.md](docs/BUILDING.md).

## Known limits

- 64-bit devices with OpenGL ES 3 and ASTC textures only.
- Only the Steam version 1.7.224s is accepted.
- The Onnamusha DLC stays locked; there is no ownership check on the device yet. One More Fight is part of the PC files and works.
- On square screens the touch buttons cover some menu text.
- The engine libraries are not built for 16 KB memory pages, so the app may not start on devices that use them.

## Help wanted

Reports from other devices are very welcome, above all Snapdragon (Adreno) phones and newer Mali ones. See [docs/TESTING.md](docs/TESTING.md).

## Licence

This port's own code is under the [MIT licence](LICENSE). That does not cover:

- **Furi** and everything in it, which belong to The Game Bakers.
- **The grass effect** in `converter/src/grass_vert.h`, which closely follows the shader in the original game.
- **Unity and Wwise**, whose libraries are inside the released app and belong to Unity Technologies and Audiokinetic.
- **Third-party code** in `third_party/` and the other open-source parts of the app, which keep their own licences: see [licenses/](licenses).
