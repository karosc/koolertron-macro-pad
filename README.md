# CMKB C9 v2 firmware

Experimental QMK firmware for the CMKB C9 v2 3×3 RGB macropad. Both keymaps
build against the Vial-QMK revision pinned in [the build script](tools/build.sh).

## Download firmware

Open **Actions → Build firmware**, select a successful run for the commit you
want, and download **cmkb-c9-v2-firmware** from **Artifacts**. Sign in to
GitHub to download the ZIP. Extract it and choose one image.

| UF2 file | Keymap |
| --- | --- |
| `cmkb_c9_v2_default.uf2` | Fixed QMK layout, editable in source |
| `cmkb_c9_v2_vial.uf2` | Remappable with Vial, including layers, macros, Tap Dance and RGB |

Pushes and pull requests trigger builds. To build a branch manually, open the
workflow on GitHub and select **Run workflow**.

## Layout

| Left | Center | Right |
| --- | --- | --- |
| Previous RGB effect | Next RGB effect | RGB on/off |
| 4 | 5 | 6 |
| 1 | 2 | 3 |

Tap the center key for `5`. Hold it until layer 1 activates to use the VS Code
shortcuts on the four keys immediately above, left, right and below it.
Release the center key to return to the base layout.

| Gesture on a direction key | VS Code action | Keystrokes sent |
| --- | --- | --- |
| Tap once | Focus the editor group in that direction | `Ctrl+K`, then `Ctrl+Arrow` |
| Tap twice within 200 ms | Move the active editor to the group in that direction | `Ctrl+K`, then `Alt+Arrow` |

In VS Code, bind each chord to its corresponding directional command. For
left focus, the command ID is `workbench.action.focusLeftGroup`.

A single tap waits for the double-tap window to close. The corner keys keep
their base actions. Layers 2 and 3 are transparent.

Both firmware images include these Tap Dances. In Vial, Tap Dance entries 0–3
are up, left, right and down. Each uses two consecutive macros (0–7), with
focus first and move second. The firmware installs them when it initializes
the layout. You can edit them in Vial and your edits persist across restarts.
Save your current Vial layout before flashing if you want to keep a copy.
Restoring an older layout can replace these defaults.

To unlock Vial, hold **top-left + bottom-right** when prompted.

## Build locally

From the repository root, run the same toolchain as CI with Docker on Linux.

```sh
docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp \
  -v "$PWD:/src" -w /src \
  ghcr.io/qmk/qmk_cli@sha256:b7d7fa8fb4432b569931de5ad59098cb788f440ed61a62c5126746b71aee0f4a \
  bash tools/build.sh
```

With a native QMK ARM toolchain and the QMK CLI installed, run
`bash tools/build.sh` directly. The script fetches Vial-QMK and its required
submodules, copies the [keyboard source](keyboards/cmkb/c9_v2) into the build
tree, and writes both UF2 files to `build-work/artifacts/`. For a subsequent
build, pass a fresh directory, e.g. `bash tools/build.sh /tmp/c9-next`.

## Hardware status

Physical hardware testing is pending. Before flashing, confirm that you can
enter the board's UF2 bootloader using its hardware controls and have a known
working image available for recovery. Copy the chosen UF2 onto the bootloader's
USB drive. Holding the middle-right key while connecting USB invokes Bootmagic
on a functioning build and clears persistent settings.
