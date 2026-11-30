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

The pad starts on **Windows (layer 0)**. Tap bottom-right to cycle through
**Windows → VS Code → Excel → Windows**. Bottom-left cycles in reverse.
The selected layer stays active after release.

| Layer | Switch colors |
| --- | --- |
| 0 · Windows | All nine amber |
| 1 · VS Code | Four direction keys blue, center orange, corners white |
| 2 · Excel | All nine green |

To change a switch color, edit its cell in the named 3×3 grid in
[layers.h](keyboards/cmkb/c9_v2/layers.h). The rows match the pad as seen
from above. For example, the middle cell of the first row under `[VS_CODE]`
controls the up key. Use a QMK color such as `{RGB_RED}` or an RGB triplet
such as `{255, 32, 0}`. To give a new keymap layer its own colors, add a grid
under its layer name and rebuild.

### Windows · amber base layer

| Left | Center | Right |
| --- | --- | --- |
| Screenshot · Win+Shift+S | Task Manager · Ctrl+Shift+Esc | Show desktop · Win+D |
| File Explorer · Win+E | Task View · Win+Tab | Switch windows · Alt+Tab |
| Previous layer | Toggle microphone · Win+Alt+K | Next layer |

The microphone shortcut works in supported Windows apps.

### VS Code · layer 1

The top-right switch inherits Show desktop from Windows. On layer 1, use the keys immediately above, left, right and below the center.

| Gesture on a direction key | VS Code action | Keystrokes sent |
| --- | --- | --- |
| Tap once | Focus the editor group in that direction | `Ctrl+K`, then `Ctrl+Arrow` |
| Tap twice within 200 ms | Move the active editor to the group in that direction | `Ctrl+K`, then `Alt+Arrow` |

Tap **top-left** once to toggle a split within the current editor group
(`Ctrl+K`, then `Ctrl+Alt+T`). Double-tap it to focus the other side of that
split (`Ctrl+K`, then `Ctrl+Alt+R`). In Vial these are macros 8 and 9 on TD7.

With layer 1 selected using the bottom-right key, tap the orange center key
once for a single editor, twice for two columns, or three times for three
columns. The dance sends one chord: `Ctrl+Alt+1`, `Ctrl+Alt+2`, or
`Ctrl+Alt+3`, respectively. In Vial, its Any keycode is `0x5721` (TD33).

In VS Code, bind each chord to its corresponding directional command. For
left focus, the command ID is `workbench.action.focusLeftGroup`.

A single tap waits for the double-tap window to close.

Both firmware images include these Tap Dances. In Vial, Tap Dance entries 0–3
are up, left, right and down. Each uses two consecutive macros (0–7), with
focus first and move second. The firmware installs them when it initializes
the layout. You can edit them in Vial and your edits persist across restarts.
Save your current Vial layout before flashing if you want to keep a copy.
Restoring an older layout can replace these defaults.

### Excel · green layer

Read each cell as single / double / triple tap.

| Left | Center | Right |
| --- | --- | --- |
| Highlight duplicates | Custom sort / Sort ascending / Sort descending | New window |
| Filter / Clear filters | Wrap text / Merge cells | Freeze panes |
| Previous layer | Text to Columns / Delete | Next layer |

These shortcuts target English-language Excel for Windows. Ribbon commands
tap and release Alt, then tap each letter (10 ms keypresses, 10 ms gaps).
Delete sends Ctrl+minus. The sort key waits for the tap sequence to finish
before sending exactly one command.

In Vial, entries TD4–TD6 are the Filter, Wrap and Text to Columns pairs.
Their individual actions are available under Custom. The three-way Sort dance
is compiled into the firmware. To reassign it in Vial, use Any with
`0x5720` (TD32).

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
