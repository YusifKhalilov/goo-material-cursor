-- Goo Material: a living blob of lime and mint slime as the mouse cursor, drawn
-- live every frame. At rest it breathes, ripples, drips and churns; motion
-- stretches it and makes it trail like jelly; hovering a link turns it into a
-- glowing hand; clicks squash it and splash; holding gathers goo and makes it
-- tremble; releasing springs it back with a burst.
-- Source, install and uninstall: https://github.com/YusifKhalilov/goo-material-cursor
-- Only one cursor plugin at a time: swap the require in hyprland.lua to go back.

local GOO = os.getenv("HOME") .. "/.local/share/goo/goo.so"

local file = io.open(GOO, "r")
if file then
  file:close()
  hl.plugin.load(GOO)
end

-- options exist only once the plugin is in (Hyprland reloads the config after loading it)
if hl.plugin.goo then
  hl.config({
    plugin = {
      goo = {
        enabled = true,
        size = 0,             -- cursor size, 0 = follow XCURSOR_SIZE / HYPRCURSOR_SIZE
        glyph_scale = 1.25,   -- glyph size relative to the cursor size
        fx = 1.0,             -- strength of the live effects (0 .. 2, 0 = none)
        wobble = 1.0,         -- surface wobble and breathing at rest (0 .. 2)
        motion = 1.0,         -- how strongly motion stretches the goo (0 = never)
        fps = 0,              -- highest frame rate of the effects (0 = the monitor's); at rest it runs at 60
        click_effects = true, -- squash, splash rings and droplets; hold tension; release bursts
        particles = true,     -- loose droplets (splashes, shedding, gathering)
        event_effects = true, -- windows opening / closing, workspace switches, urgency, submaps
        ambient = true,       -- droplets hopping off the surface at rest
        drips = true,         -- drips growing, pinching off and falling
      },
    },
  })
end

-- The same goo, pre-rendered as an animated Xcursor theme, for XWayland apps and
-- clients that draw their own cursor. Loaded after the theme so it has the last word.
hl.env("XCURSOR_THEME", "Goo")
