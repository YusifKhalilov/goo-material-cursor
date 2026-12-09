# Goo Material

A living blob of lime and mint slime as your mouse cursor. It breathes, ripples, drips and churns even when the mouse is still, wobbles like jelly when you move it, and splashes when you click.

![Goo Material demo: idle, movement, hover, click, hold, release, text, drag, loading](docs/demo.gif)

A **live Hyprland cursor plugin** (every frame drawn as you use it, reacting to motion, hover, clicks, holds and drags) plus an **animated Xcursor theme** (`Goo`) for every other app and desktop. Both cover all 24 standard cursor shapes under 120 cursor names.

## Every cursor

![all 24 Goo Material cursor shapes, animated](docs/gallery.gif)

## What it does

| State | What happens |
|---|---|
| Idle (always) | It breathes, ripples travel over the surface, mint patches flow, drips swell, pinch off and fall, bubbles rise and gloss drifts; now and then a droplet hops off and falls back in. |
| Movement | It stretches along the motion and the body trails behind the tip like jelly; when it stops it wobbles. Fast motion sheds droplets. |
| Hover (links) | It melts into a hand with pulsing tap marks and a glow; the churn runs twice as fast, with more mint and stronger wobble. |
| Click | Squash, a wavy splash ring and droplets: lime for left, mint for right, both for middle. |
| Hold | Tension rises: droplets are pulled in and merge, the body trembles, brightens and glows. |
| Release | It springs back with an elastic overshoot and the stored energy bursts out as droplets and a ring. |
| Drag | Stronger stretching and trailing, and more shedding. |
| Loading | A ring of blobs with a swell running round it, or a mini ring beside the arrow. |
| Shape change | The old shape's goo melts into the new one. |
| Desktop events | Workspace switch: it sloshes. Window open: a ring; close: a splash. Urgent window: amber pulse; submap: mint glow. |

## Install

### Hyprland: the live cursor (recommended)

One command, no clone needed:

```bash
bash <(curl -fsSL https://raw.githubusercontent.com/YusifKhalilov/goo-material-cursor/main/install.sh)
```

or from a clone:

```bash
git clone https://github.com/YusifKhalilov/goo-material-cursor
cd goo-material-cursor
make install
```

This builds the plugin for **your** Hyprland, renders the animated Xcursor theme
and switches you over, live, without logging out. Everything goes to your home
directory, nothing needs root:

| What | Where |
|---|---|
| Hyprland plugin (the live cursor) | `~/.local/share/goo/goo.so` |
| Animated Xcursor theme `Goo` | `~/.local/share/icons/Goo` |
| Plugin settings | `~/.config/hypr/goo.lua` |
| One line in your config | `require("hypr.goo")` in `~/.config/hypr/hyprland.lua` |

Requirements: Hyprland with a Lua config (`~/.config/hypr/hyprland.lua`, as on
Omarchy; tested with Hyprland 0.56.2 on Arch), the Hyprland headers and a C++23
compiler. On Arch / Omarchy:

```bash
sudo pacman -S --needed base-devel pkgconf python zlib git hyprland
```

`./install.sh --no-activate` installs without switching your cursor.

> **After a Hyprland update** run the install command again: a Hyprland plugin is
> built for one exact Hyprland version. Until you do, Hyprland refuses to load the
> stale build and you get the animated `Goo` Xcursor theme instead (still alive,
> just not reactive).

### Any desktop: the animated Xcursor theme only

The Xcursor theme loops every cursor shape seamlessly (3 s, 20 fps, sizes 24 / 32 / 48)
and works on GNOME, KDE, Sway, X11 and the rest. Prebuilt, no compiler:

```bash
mkdir -p ~/.local/share/icons
curl -fsSL https://github.com/YusifKhalilov/goo-material-cursor/releases/latest/download/Goo.tar.gz | tar -xz -C ~/.local/share/icons
gsettings set org.gnome.desktop.interface cursor-theme Goo   # GNOME / GTK; on KDE pick it in System Settings
```

or from a clone: `make install-theme` (sets it as your cursor theme too, and
`make uninstall` undoes it).

## Uninstall

```bash
~/.local/share/goo/uninstall.sh
```

(or `make uninstall` in the clone). It unloads the plugin, removes every file the
installer added and its line in `hyprland.lua` (keeping a backup), switches back on
the cursor plugin it replaced, and restores your previous cursor theme. Apps that were
already running keep their cursor until they are restarted.

The prebuilt theme alone: `rm -rf ~/.local/share/icons/Goo`.

## Configuration

Edit `~/.config/hypr/goo.lua` (Hyprland reloads it on save):

| Option | Default | |
|---|---|---|
| `enabled` | `true` | the goo is the cursor |
| `size` | `0` | cursor size in logical px, 0 = follow `XCURSOR_SIZE` / `HYPRCURSOR_SIZE` |
| `glyph_scale` | `1.25` | glyph size relative to the cursor size |
| `fx` | `1.0` | strength of the live effects (0 .. 2, 0 = none) |
| `wobble` | `1.0` | surface wobble and breathing at rest (0 .. 2) |
| `motion` | `1.0` | how strongly motion stretches the goo (0 = never) |
| `fps` | `0` | highest frame rate (0 = the monitor's); at rest it runs at 60 |
| `click_effects` | `true` | squash, splash rings and droplets; hold tension; release bursts |
| `particles` | `true` | loose droplets (splashes, shedding, gathering) |
| `event_effects` | `true` | windows opening / closing, workspaces, urgency, submaps |
| `ambient` | `true` | droplets hopping off the surface at rest |
| `drips` | `true` | drips growing, pinching off and falling |

## Commands

```bash
hyprctl goo status                 # is it the cursor? frames keep climbing even when the pointer is still
hyprctl goo dump /tmp/frame.pam    # the frame on screen right now
hyprctl goo burst [left|right|middle]
hyprctl goo press; sleep 1; hyprctl goo release    # hold, then release
hyprctl goo gust 1 | ignite | open | close | urgent    # desktop-event effects
```

## Good to know

* The reactive effects (motion, hover, clicks, hold, release, drag) come from the
  Hyprland plugin, which draws every frame as you use it. Cursors that apps draw
  themselves (XWayland apps, some toolkits) use the `Goo` Xcursor theme, which is
  animated too, but as a fixed loop per shape.
* Only one cursor plugin can own the cursor. The installer switches off the other
  plugins of this family (Goo Material, Inferno Flat and their siblings) and the uninstaller switches them back on.
* The hotspot never moves: all deformation is anchored at the clicking point.
* Hyprland with the classic `hyprland.conf` (no `hyprland.lua`): the installer sets
  up only the animated Xcursor theme; the live plugin is set up through the Lua config.

## How it works

* `engine/`: every shape is a 2D signed distance field (rounded polygons, capsules, metaball rings) smooth-unioned with drips, shaded flat: a lime body with flowing mint patches, rim shading, gloss spots, rising bubbles, an outline and a soft shadow. Analytic anti-aliasing at the exact cursor size and scale; every idle motion is periodic over 3 s.
* `plugin/`: the Hyprland plugin. It hooks Hyprland's cursor manager to learn which
  shape is wanted, simulates and renders on a worker thread one frame behind, and hands
  finished frames to Hyprland (60 fps at rest, up to the monitor's rate while it moves).
* `tools/preview.cpp`: `build/goopreview sheet SCENARIO out.png` contact sheets, `bench`,
  `export` (the Xcursor frames), and `demo` / `gallery` (the GIFs above, `make gifs`).
* `theme/build-xcursor.py`: packs the exported frames into the Xcursor theme;
  `make dist` makes the release tarball.

Nothing is pre-drawn: every pixel of the GIFs, the theme and the live cursor comes
from the same code.

## License

MIT, see [LICENSE](LICENSE).

See also: [Inferno Flat](https://github.com/YusifKhalilov/inferno-flat-cursor), another living cursor built the same way.
