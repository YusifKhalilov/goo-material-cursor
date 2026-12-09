#pragma once

// Goo Material: a living blob of lime / mint slime as the mouse cursor.
//
// Every cursor shape is a 2D signed distance field (rounded polygons, capsules,
// metaball rings) smooth-unioned with drips that grow, pinch off and fall. The
// field is shaded flat: a lime body with mint patches that flow through it, a
// darker rim on the lower right, a pale light rim and gloss spots on the upper
// left, bubbles rising inside, and a dark outline plus a soft drop shadow for
// contrast on any background. Everything is anti-aliased analytically, at the
// exact cursor size and monitor scale.
//
// It never stops moving: the surface breathes and ripples, the patches flow,
// the drips cycle, the bubbles rise. Live input deforms it: motion stretches it
// and makes it trail behind the tip like jelly (and wobble when it stops),
// fast motion sheds droplets, hovering a link turns it into a hand that glows
// and churns faster, a press squashes it and splashes, holding gathers goo into
// it and makes it tremble, releasing springs it back with a burst. Droplets and
// splash rings are part of the same field, so they merge back into the body.
//
// All deformation is anchored at the hotspot: the clicking point never moves.
//
// No Hyprland dependency: the plugin drives it from a worker thread and the
// preview tool renders it offline (contact sheets, Xcursor export).

#include <cstdint>
#include <optional>
#include <random>
#include <string>
#include <string_view>
#include <vector>

namespace GOO {

    struct V2 {
        float x = 0.F, y = 0.F;
    };

    enum class Shape : uint8_t {
        ARROW = 0,
        POINTER,
        TEXT,
        VTEXT,
        WAIT,
        PROGRESS,
        CROSSHAIR,
        MOVE,
        GRAB,
        GRABBING,
        NOT_ALLOWED,
        HELP,
        CONTEXT_MENU,
        COPY,
        ALIAS,
        CELL,
        ZOOM_IN,
        ZOOM_OUT,
        RESIZE_NS,
        RESIZE_EW,
        RESIZE_NWSE,
        RESIZE_NESW,
        COL_RESIZE,
        ROW_RESIZE,
        COUNT,
    };

    std::optional<Shape>                       shapeFromName(std::string_view name);
    const char*                                shapeName(Shape s);
    std::vector<std::pair<std::string, Shape>> allShapeNames();

    enum class Ev : uint8_t {
        PRESS,        // button: 0 left, 1 right, 2 middle
        RELEASE,      // button
        SCROLL,       // x, y: notches (+y = scrolled down)
        GUST,         // x: workspace change direction (-1 / 1)
        WINDOW_OPEN,  //
        WINDOW_CLOSE, //
        URGENT,       //
        SUBMAP,       // x > 0: a submap is active
        IGNITE,       // x > 0: the cursor (re)appears from nothing
    };

    struct Event {
        Ev    kind   = Ev::PRESS;
        int   button = 0;
        float x = 0.F, y = 0.F;
    };

    // every idle animation repeats exactly after this many seconds (the Xcursor loop)
    constexpr float LOOP = 3.F;

    struct Settings {
        float cursorSize   = 24.F;  // logical px, the user's cursor size
        float scale        = 1.F;   // buffer px per logical px
        float glyphScale   = 1.25F; // glyph size relative to the cursor size
        float fx           = 1.F;   // strength of the live effects (0 = none)
        float wobble       = 1.F;   // surface wobble / breathing (0 .. 2)
        float motion       = 1.F;   // how strongly motion stretches the goo (0 = never)
        bool  clickEffects = true;  // squash, splash rings, droplets on clicks
        bool  particles    = true;  // droplets (splashes, shedding, gathering)
        bool  drips        = true;  // drips growing and falling off the body
        bool  ambient      = true;  // random droplets hopping off the surface at rest

        bool  operator==(const Settings&) const = default;
    };

    struct FrameInput {
        float              dt    = 1.F / 60.F;
        V2                 moved = {}; // logical px the pointer moved since the previous step
        Shape              shape = Shape::ARROW;
        std::vector<Event> events;
    };

    struct Col {
        float r = 1.F, g = 1.F, b = 1.F;
    };

    class Engine {
      public:
        explicit Engine(const Settings& s = {});

        void        configure(const Settings& s);
        void        step(const FrameInput& in);
        // premultiplied ARGB8888 (little endian: B G R A bytes), pixelSize() square
        void        render(uint8_t* bgra, int strideBytes);

        int         pixelSize() const {
            return m_P;
        }
        float logicalSize() const {
            return m_L;
        }
        // hotspot in logical px from the canvas' top-left corner (depends on the shape)
        V2          hotspot() const;
        float       desiredFps(float maxFps) const;
        std::string debug() const;

      private:
        struct Drop {
            V2    p, v;               // u, glyph space (origin = hotspot), u/s
            float r = 0.8F, age = 0.F, life = 0.6F;
            float grav = 1.F;         // gravity multiplier
            float tint = -1.F;        // -1 body patches, 0 lime, 1 mint
            bool  world   = true;     // stays where it is on screen while the cursor moves
            bool  gather  = false;    // pulled into the body's core (hold)
            float delay   = 0.F;
        };
        struct Ripple {
            V2    c;
            float age = 0.F, life = 0.4F, r0 = 0.5F, r1 = 6.F, w0 = 0.8F, delay = 0.F;
            float tint  = -1.F;
            bool  world = true;
        };

        void  allocate();
        bool  arrowClass(Shape s) const;
        V2    originPx() const; // the hotspot, buffer px (glyph space origin)
        float upx() const;      // buffer px per u

        // the field, glyph space (u)
        V2    deform(V2 p) const;
        float geom(Shape s, V2 q, float& tint) const;
        float drips(Shape s, V2 q) const;
        float body(Shape s, V2 q, float& tint) const;
        float field(V2 p, float& tint) const;
        float ink(Shape s, V2 q) const;
        float patches(V2 q) const;

        void  splash(V2 at, int n, float speed, float tint, float up = 1.F);
        void  onEvent(const Event& e);
        float rnd(float a, float b);
        V2    core() const;

        Settings           m_set;

        // canvas
        int                m_P = 32;
        float              m_L = 32.F;
        float              m_U = 1.25F; // logical px per glyph unit
        std::vector<float> m_D;         // field, buffer px (signed)
        std::vector<float> m_T;         // tint per pixel

        // state
        Shape              m_shape = Shape::ARROW, m_prev = Shape::ARROW;
        float              m_morph = 1.F;
        double             m_time  = 0.0;
        // idle phases, in cycles (all idle motion is periodic over LOOP)
        float              m_flow = 0.F, m_wave = 0.F, m_breath = 0.F, m_drip = 0.F, m_bub = 0.F, m_spin = 0.F;
        float              m_hot    = 0.F; // hover 0..1
        int                m_pressed = 0;
        float              m_charge  = 0.F; // hold tension 0..1
        float              m_gatherT = 0.F;
        V2                 m_vel;           // u/s, smoothed
        V2                 m_J, m_JV;       // jelly lag (u) and its velocity
        V2                 m_dir = {1.F, 0.F};
        float              m_stretch = 0.F;
        float              m_sq = 0.F, m_sqV = 0.F;       // press squash spring
        float              m_reveal = 1.F, m_revV = 0.F;  // ignite
        float              m_urgent  = 0.F;
        bool               m_submap  = false;
        float              m_submapK = 0.F;
        float              m_shedT   = 0.F;
        float              m_nextHop = 1.5F;
        bool               m_dragging = false;

        std::vector<Drop>   m_drops;
        std::vector<Ripple> m_ripples;
        std::mt19937        m_rng{0x900dU};
    };
}
