#include "goo.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <format>

namespace GOO {

    namespace {
        struct NameMap {
            const char* name;
            Shape       shape;
        };
        constexpr NameMap NAMES[] = {
            {"default", Shape::ARROW},
            {"left_ptr", Shape::ARROW},
            {"arrow", Shape::ARROW},
            {"top_left_arrow", Shape::ARROW},
            {"left-arrow", Shape::ARROW},
            {"pointer", Shape::POINTER},
            {"hand", Shape::POINTER},
            {"hand1", Shape::POINTER},
            {"hand2", Shape::POINTER},
            {"pointing_hand", Shape::POINTER},
            {"9d800788f1b08800ae810202380a0822", Shape::POINTER},
            {"e29285e634086352946a0e7090d73106", Shape::POINTER},
            {"text", Shape::TEXT},
            {"xterm", Shape::TEXT},
            {"ibeam", Shape::TEXT},
            {"vertical-text", Shape::VTEXT},
            {"wait", Shape::WAIT},
            {"watch", Shape::WAIT},
            {"clock", Shape::WAIT},
            {"progress", Shape::PROGRESS},
            {"left_ptr_watch", Shape::PROGRESS},
            {"half-busy", Shape::PROGRESS},
            {"08e8e1c95fe2fc01f976f1e063a24ccd", Shape::PROGRESS},
            {"3ecb610c1bf2410f44200f48c40d3599", Shape::PROGRESS},
            {"crosshair", Shape::CROSSHAIR},
            {"cross", Shape::CROSSHAIR},
            {"tcross", Shape::CROSSHAIR},
            {"cross_reverse", Shape::CROSSHAIR},
            {"diamond_cross", Shape::CROSSHAIR},
            {"color-picker", Shape::CROSSHAIR},
            {"move", Shape::MOVE},
            {"all-scroll", Shape::MOVE},
            {"all-resize", Shape::MOVE},
            {"fleur", Shape::MOVE},
            {"size_all", Shape::MOVE},
            {"4498f0e0c1937ffe01fd06f973665830", Shape::MOVE},
            {"9081237383d90e509aa00f00170e968f", Shape::MOVE},
            {"grab", Shape::GRAB},
            {"openhand", Shape::GRAB},
            {"fleur_open", Shape::GRAB},
            {"5aca4d189052212118709018842178c0", Shape::GRAB},
            {"grabbing", Shape::GRABBING},
            {"closedhand", Shape::GRABBING},
            {"dnd-move", Shape::GRABBING},
            {"208530c400c041818281048008011002", Shape::GRABBING},
            {"fcf21c00b30f7e3f83fe0dfd12e71cff", Shape::GRABBING},
            {"not-allowed", Shape::NOT_ALLOWED},
            {"no-drop", Shape::NOT_ALLOWED},
            {"forbidden", Shape::NOT_ALLOWED},
            {"crossed_circle", Shape::NOT_ALLOWED},
            {"circle", Shape::NOT_ALLOWED},
            {"dnd-no-drop", Shape::NOT_ALLOWED},
            {"dnd-none", Shape::NOT_ALLOWED},
            {"03b6e0fcb3499374a867c041f52298f0", Shape::NOT_ALLOWED},
            {"help", Shape::HELP},
            {"question_arrow", Shape::HELP},
            {"left_ptr_help", Shape::HELP},
            {"whats_this", Shape::HELP},
            {"dnd-ask", Shape::HELP},
            {"5c6cd98b3f3ebcb1f9c7f1c204630408", Shape::HELP},
            {"d9ce0ab605698f320427677b458ad60b", Shape::HELP},
            {"context-menu", Shape::CONTEXT_MENU},
            {"copy", Shape::COPY},
            {"dnd-copy", Shape::COPY},
            {"1081e37283d90000800003c07f3ef6bf", Shape::COPY},
            {"6407b0e94181790501fd1e167b474872", Shape::COPY},
            {"alias", Shape::ALIAS},
            {"link", Shape::ALIAS},
            {"dnd-link", Shape::ALIAS},
            {"3085a0e285430894940527032f8b26df", Shape::ALIAS},
            {"640fb0e74195791501fd1ed57b41487f", Shape::ALIAS},
            {"cell", Shape::CELL},
            {"plus", Shape::CELL},
            {"zoom-in", Shape::ZOOM_IN},
            {"zoom-out", Shape::ZOOM_OUT},
            {"ns-resize", Shape::RESIZE_NS},
            {"n-resize", Shape::RESIZE_NS},
            {"s-resize", Shape::RESIZE_NS},
            {"top_side", Shape::RESIZE_NS},
            {"bottom_side", Shape::RESIZE_NS},
            {"sb_v_double_arrow", Shape::RESIZE_NS},
            {"v_double_arrow", Shape::RESIZE_NS},
            {"size_ver", Shape::RESIZE_NS},
            {"double_arrow", Shape::RESIZE_NS},
            {"00008160000006810000408080010102", Shape::RESIZE_NS},
            {"2870a09082c103050810ffdffffe0204", Shape::RESIZE_NS},
            {"ew-resize", Shape::RESIZE_EW},
            {"e-resize", Shape::RESIZE_EW},
            {"w-resize", Shape::RESIZE_EW},
            {"left_side", Shape::RESIZE_EW},
            {"right_side", Shape::RESIZE_EW},
            {"sb_h_double_arrow", Shape::RESIZE_EW},
            {"h_double_arrow", Shape::RESIZE_EW},
            {"size_hor", Shape::RESIZE_EW},
            {"028006030e0e7ebffc7f7070c0600140", Shape::RESIZE_EW},
            {"14fef782d02440884392942c11205230", Shape::RESIZE_EW},
            {"nwse-resize", Shape::RESIZE_NWSE},
            {"nw-resize", Shape::RESIZE_NWSE},
            {"se-resize", Shape::RESIZE_NWSE},
            {"top_left_corner", Shape::RESIZE_NWSE},
            {"bottom_right_corner", Shape::RESIZE_NWSE},
            {"bd_double_arrow", Shape::RESIZE_NWSE},
            {"size_fdiag", Shape::RESIZE_NWSE},
            {"ul_angle", Shape::RESIZE_NWSE},
            {"lr_angle", Shape::RESIZE_NWSE},
            {"c7088f0f3e6c8088236ef8e1e3e70000", Shape::RESIZE_NWSE},
            {"nesw-resize", Shape::RESIZE_NESW},
            {"ne-resize", Shape::RESIZE_NESW},
            {"sw-resize", Shape::RESIZE_NESW},
            {"top_right_corner", Shape::RESIZE_NESW},
            {"bottom_left_corner", Shape::RESIZE_NESW},
            {"fd_double_arrow", Shape::RESIZE_NESW},
            {"size_bdiag", Shape::RESIZE_NESW},
            {"ur_angle", Shape::RESIZE_NESW},
            {"ll_angle", Shape::RESIZE_NESW},
            {"fcf1c3c7cd4491d801f1e1c78f100000", Shape::RESIZE_NESW},
            {"col-resize", Shape::COL_RESIZE},
            {"split_h", Shape::COL_RESIZE},
            {"row-resize", Shape::ROW_RESIZE},
            {"split_v", Shape::ROW_RESIZE},
        };

        constexpr const char* SHAPE_NAMES[] = {"arrow",     "pointer",  "text",        "vtext", "wait",         "progress", "crosshair", "move",
                                               "grab",      "grabbing", "not-allowed", "help",  "context-menu", "copy",     "alias",     "cell",
                                               "zoom-in",   "zoom-out", "ns-resize",   "ew-resize", "nwse-resize", "nesw-resize", "col-resize", "row-resize"};

        constexpr float TAU = 6.28318530718F;

        // palette (sRGB, the concept sheet's lime and mint on near-black)
        constexpr Col LIME     = {0.66F, 0.95F, 0.16F};
        constexpr Col MINT     = {0.13F, 0.93F, 0.74F};
        constexpr Col PALE     = {0.90F, 1.00F, 0.70F};
        constexpr Col GLOSS    = {0.97F, 1.00F, 0.89F};
        constexpr Col SHADEMUL = {0.50F, 0.70F, 0.62F};
        constexpr Col OUTLINE  = {0.025F, 0.075F, 0.055F};
        constexpr Col SHADOW   = {0.0F, 0.03F, 0.02F};
        constexpr Col AMBER    = {1.0F, 0.66F, 0.12F};
        constexpr Col CHARGE   = {0.86F, 1.0F, 0.93F};

        // canvas, in glyph units: the hotspot of arrow-like shapes sits BEFORE u
        // from the top-left corner, the others in the middle
        constexpr float CANVAS = 44.F, BEFORE = 11.F;

        Col mix(Col a, Col b, float k) {
            return {a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k, a.b + (b.b - a.b) * k};
        }
        Col mul(Col a, Col b) {
            return {a.r * b.r, a.g * b.g, a.b * b.b};
        }
        float clamp01(float x) {
            return std::clamp(x, 0.F, 1.F);
        }
        float smooth(float e0, float e1, float x) {
            const float t = clamp01((x - e0) / (e1 - e0));
            return t * t * (3.F - 2.F * t);
        }
        float ease(float t) {
            t = clamp01(t);
            return t * t * (3.F - 2.F * t);
        }
        float easeOut(float t) {
            t = clamp01(t);
            return 1.F - (1.F - t) * (1.F - t) * (1.F - t);
        }
        float fract(float x) {
            return x - std::floor(x);
        }
        float len(V2 a) {
            return std::sqrt(a.x * a.x + a.y * a.y);
        }
        V2 sub(V2 a, V2 b) {
            return {a.x - b.x, a.y - b.y};
        }
        float dot(V2 a, V2 b) {
            return a.x * b.x + a.y * b.y;
        }
        // q rotated by -a: evaluates a shape rotated by +a
        V2 rot(V2 q, float a) {
            const float c = std::cos(a), s = std::sin(a);
            return {c * q.x + s * q.y, -s * q.x + c * q.y};
        }
        float hash(int i, float salt) {
            return fract(std::sin(static_cast<float>(i) * 12.9898F + salt * 78.233F) * 43758.5453F);
        }

        // polynomial smooth minimum: the goo
        float smin(float a, float b, float k) {
            const float h = std::max(k - std::abs(a - b), 0.F) / k;
            return std::min(a, b) - h * h * k * 0.25F;
        }

        float circle(V2 q, V2 c, float r) {
            return len(sub(q, c)) - r;
        }
        float capsule(V2 q, V2 a, V2 b, float r) {
            const V2    pa = sub(q, a), ba = sub(b, a);
            const float h  = clamp01(dot(pa, ba) / std::max(1e-6F, dot(ba, ba)));
            return len({pa.x - ba.x * h, pa.y - ba.y * h}) - r;
        }
        float roundBox(V2 q, V2 c, V2 half, float r) {
            const float qx = std::abs(q.x - c.x) - half.x + r, qy = std::abs(q.y - c.y) - half.y + r;
            return len({std::max(qx, 0.F), std::max(qy, 0.F)}) + std::min(std::max(qx, qy), 0.F) - r;
        }
        float ring(V2 q, V2 c, float R, float w) {
            return std::abs(len(sub(q, c)) - R) - w;
        }
        template <size_t N>
        float poly(V2 p, const V2 (&v)[N]) {
            float d = dot(sub(p, v[0]), sub(p, v[0]));
            float s = 1.F;
            for (size_t i = 0, j = N - 1; i < N; j = i, ++i) {
                const V2    e = sub(v[j], v[i]), w = sub(p, v[i]);
                const float h = clamp01(dot(w, e) / dot(e, e));
                const V2    b = {w.x - e.x * h, w.y - e.y * h};
                d             = std::min(d, dot(b, b));
                const bool c1 = p.y >= v[i].y, c2 = p.y < v[j].y, c3 = e.x * w.y > e.y * w.x;
                if ((c1 && c2 && c3) || (!c1 && !c2 && !c3))
                    s = -s;
            }
            return s * std::sqrt(d);
        }
        // a cone of goo: radius r1 at a, r2 at a + (0, h) (h along +y, i.e. down)
        float unevenCapsule(V2 p, float r1, float r2, float h) {
            if (h <= std::abs(r1 - r2) + 1e-3F)
                return std::min(len(p) - r1, len({p.x, p.y - h}) - r2);
            p.x           = std::abs(p.x);
            const float b = (r1 - r2) / h;
            const float a = std::sqrt(1.F - b * b);
            const float k = p.x * -b + p.y * a;
            if (k < 0.F)
                return len(p) - r1;
            if (k > a * h)
                return len({p.x, p.y - h}) - r2;
            return p.x * a + p.y * b - r1;
        }

        // ---------------------------------------------------------------
        // glyphs (u; origin = hotspot; y down; ~25 u tall)

        constexpr V2 ARROW_P[] = {{1.3F, 1.3F}, {1.3F, 20.6F}, {6.0F, 16.6F}, {9.4F, 24.0F}, {13.0F, 22.4F}, {9.8F, 15.1F}, {15.8F, 15.0F}};
        float arrow(V2 q) {
            return poly(q, ARROW_P) - 1.0F;
        }

        // two-headed arrow along x, tips at +-half
        float dblArrow(V2 q, float half) {
            const float shaft = capsule(q, {-half + 4.4F, 0.F}, {half - 4.4F, 0.F}, 1.25F);
            const V2    a     = {std::abs(q.x), q.y};
            const V2    TRI[] = {{half - 0.75F, 0.F}, {half - 4.3F, 3.0F}, {half - 4.3F, -3.0F}};
            return smin(shaft, poly(a, TRI) - 0.7F, 0.9F);
        }

        float openHand(V2 q) {
            float f = capsule(q, {-3.0F, -2.0F}, {-3.9F, -9.2F}, 1.75F);
            f       = std::min(f, capsule(q, {0.4F, -2.0F}, {0.4F, -10.5F}, 1.8F));
            f       = std::min(f, capsule(q, {3.8F, -2.0F}, {4.6F, -9.4F}, 1.75F));
            f       = std::min(f, capsule(q, {6.3F, 0.0F}, {8.0F, -6.2F}, 1.55F));
            const float palm  = roundBox(q, {0.7F, 2.6F}, {5.4F, 4.4F}, 3.2F);
            const float thumb = capsule(q, {-4.4F, 3.6F}, {-9.0F, -0.6F}, 1.8F);
            return smin(smin(f, palm, 1.2F), thumb, 1.0F);
        }

        float fist(V2 q) {
            float k = circle(q, {-3.9F, -2.6F}, 1.95F);
            k       = std::min(k, circle(q, {-0.5F, -3.3F}, 2.0F));
            k       = std::min(k, circle(q, {2.9F, -3.1F}, 1.95F));
            k       = std::min(k, circle(q, {5.9F, -2.0F}, 1.75F));
            const float palm  = roundBox(q, {0.6F, 1.8F}, {6.0F, 4.3F}, 3.3F);
            const float thumb = capsule(q, {-6.4F, 2.0F}, {-1.2F, -0.2F}, 1.6F);
            return smin(smin(k, palm, 1.1F), thumb, 0.7F);
        }

        // ---------------------------------------------------------------
        // per-shape decoration: drips, gloss spots, bubbles, the core

        struct Drip {
            float x, y, len, r, ph;
        };
        struct Gloss {
            float x, y, rx, ry, ang;
        };
        struct Info {
            bool               arrowClass = false;
            V2                 core;
            V2                 b0, b1; // where bubbles rise
            int                bubbles = 0;
            std::vector<Drip>  drips;
            std::vector<Gloss> gloss;
            bool               ink = false;
        };

        const Info& info(Shape s) {
            static const std::vector<Info> TABLE = [] {
                std::vector<Info> t(static_cast<size_t>(Shape::COUNT));
                const Info ARROW_I = {
                    .arrowClass = true,
                    .core       = {6.0F, 12.0F},
                    .b0         = {2.6F, 5.5F},
                    .b1         = {7.5F, 19.0F},
                    .bubbles    = 3,
                    .drips      = {{2.0F, 21.0F, 3.4F, 0.95F, 0.0F}, {10.6F, 24.0F, 2.6F, 0.85F, 0.45F}, {13.4F, 15.6F, 3.4F, 0.8F, 0.72F}},
                    .gloss      = {{3.6F, 6.6F, 0.85F, 2.3F, -0.42F}, {5.2F, 11.6F, 0.6F, 0.6F, 0.F}},
                };
                auto set = [&](Shape s, Info i) { t[static_cast<size_t>(s)] = std::move(i); };
                set(Shape::ARROW, ARROW_I);
                set(Shape::POINTER,
                    {.arrowClass = true,
                     .core       = {5.0F, 15.5F},
                     .b0         = {0.0F, 12.5F},
                     .b1         = {11.0F, 21.0F},
                     .bubbles    = 3,
                     .drips      = {{1.2F, 22.0F, 2.8F, 0.95F, 0.2F}, {9.8F, 22.0F, 3.4F, 0.9F, 0.62F}, {-5.4F, 13.6F, 2.0F, 0.75F, 0.88F}},
                     .gloss      = {{-0.8F, 4.6F, 0.6F, 1.9F, 0.F}, {1.6F, 15.0F, 0.9F, 0.9F, 0.F}}});
                set(Shape::TEXT,
                    {.core  = {0.F, 0.F},
                     .drips = {{-2.9F, -8.4F, 2.0F, 0.75F, 0.1F}, {3.0F, 10.0F, 2.6F, 0.85F, 0.55F}, {-2.5F, 10.0F, 1.8F, 0.75F, 0.85F}},
                     .gloss = {{-0.35F, -3.2F, 0.35F, 2.0F, 0.F}}});
                set(Shape::VTEXT, {.core = {0.F, 0.F}, .drips = {{-8.4F, 3.0F, 2.4F, 0.8F, 0.3F}, {8.0F, 3.0F, 1.8F, 0.75F, 0.75F}, {2.2F, 1.0F, 1.6F, 0.6F, 0.5F}}});
                set(Shape::WAIT, {.core = {0.F, 0.F}});
                Info progress = ARROW_I;
                progress.drips.pop_back();
                set(Shape::PROGRESS, progress);
                set(Shape::CROSSHAIR, {.core = {0.F, 0.F}, .drips = {{-10.3F, 1.2F, 2.2F, 0.75F, 0.3F}, {10.4F, 1.2F, 1.6F, 0.7F, 0.75F}, {0.F, 11.6F, 1.8F, 0.75F, 0.5F}}});
                set(Shape::MOVE,
                    {.core = {0.F, 0.F}, .drips = {{-9.6F, 2.6F, 2.0F, 0.75F, 0.2F}, {9.8F, 2.6F, 2.4F, 0.75F, 0.62F}, {0.F, 12.6F, 1.6F, 0.7F, 0.9F}}, .gloss = {{-1.0F, -1.0F, 0.6F, 0.6F, 0.F}}});
                set(Shape::GRAB,
                    {.core    = {0.7F, 2.6F},
                     .b0      = {-3.0F, 0.F},
                     .b1      = {4.5F, 6.0F},
                     .bubbles = 2,
                     .drips   = {{-1.6F, 6.6F, 2.6F, 0.9F, 0.15F}, {3.8F, 6.6F, 3.0F, 0.85F, 0.6F}},
                     .gloss   = {{-4.0F, -7.0F, 0.5F, 1.4F, -0.12F}, {-1.5F, 1.0F, 0.8F, 0.8F, 0.F}}});
                set(Shape::GRABBING,
                    {.core    = {0.6F, 1.8F},
                     .b0      = {-3.0F, 0.F},
                     .b1      = {4.5F, 5.5F},
                     .bubbles = 2,
                     .drips   = {{-1.8F, 5.8F, 2.6F, 0.9F, 0.3F}, {3.6F, 5.8F, 3.2F, 0.85F, 0.78F}},
                     .gloss   = {{-4.4F, -3.2F, 0.6F, 0.6F, 0.F}, {-1.4F, 0.6F, 0.9F, 0.8F, 0.F}}});
                set(Shape::NOT_ALLOWED, {.core = {0.F, 0.F}, .drips = {{-3.8F, 8.0F, 2.6F, 0.85F, 0.25F}, {3.6F, 8.0F, 2.0F, 0.8F, 0.7F}}, .gloss = {{-5.2F, -4.6F, 0.45F, 1.3F, 0.75F}}});
                Info help = progress;
                help.ink  = true;
                set(Shape::HELP, help);
                set(Shape::CONTEXT_MENU, help);
                set(Shape::COPY, help);
                set(Shape::ALIAS, help);
                set(Shape::CELL, {.core = {0.F, 0.F}, .drips = {{-5.4F, 1.6F, 2.2F, 0.8F, 0.35F}, {1.4F, 7.6F, 2.4F, 0.8F, 0.8F}}, .gloss = {{-5.0F, -0.6F, 1.1F, 0.4F, 0.F}}});
                set(Shape::ZOOM_IN, {.core = {0.F, 0.F}, .drips = {{9.6F, 10.8F, 2.4F, 0.8F, 0.4F}, {-2.4F, 6.2F, 1.8F, 0.7F, 0.85F}}, .gloss = {{-3.9F, -2.6F, 0.4F, 1.1F, 0.6F}}});
                set(Shape::ZOOM_OUT, t[static_cast<size_t>(Shape::ZOOM_IN)]);
                set(Shape::RESIZE_NS, {.core = {0.F, 0.F}, .drips = {{-2.5F, -6.7F, 2.2F, 0.7F, 0.3F}, {2.6F, -6.7F, 1.8F, 0.7F, 0.75F}, {0.F, 11.4F, 1.6F, 0.7F, 0.55F}}});
                set(Shape::RESIZE_EW, {.core = {0.F, 0.F}, .drips = {{-8.2F, 2.6F, 2.2F, 0.75F, 0.2F}, {8.4F, 2.6F, 2.6F, 0.75F, 0.65F}, {0.F, 1.0F, 1.4F, 0.6F, 0.9F}}});
                set(Shape::RESIZE_NWSE, {.core = {0.F, 0.F}, .drips = {{4.4F, 8.6F, 2.4F, 0.75F, 0.35F}, {-6.6F, -2.6F, 1.8F, 0.7F, 0.8F}}});
                set(Shape::RESIZE_NESW, {.core = {0.F, 0.F}, .drips = {{-4.4F, 8.6F, 2.4F, 0.75F, 0.5F}, {6.6F, -2.6F, 1.8F, 0.7F, 0.05F}}});
                set(Shape::COL_RESIZE, {.core = {0.F, 0.F}, .drips = {{-8.2F, 2.6F, 2.2F, 0.75F, 0.2F}, {8.4F, 2.6F, 2.6F, 0.75F, 0.65F}, {0.F, 7.6F, 1.8F, 0.7F, 0.4F}}});
                set(Shape::ROW_RESIZE, {.core = {0.F, 0.F}, .drips = {{-2.5F, -6.7F, 2.0F, 0.7F, 0.3F}, {5.8F, 0.6F, 2.4F, 0.7F, 0.75F}, {0.F, 11.4F, 1.5F, 0.7F, 0.1F}}});
                return t;
            }();
            return TABLE[std::min(static_cast<size_t>(s), TABLE.size() - 1)];
        }

        bool hoverShape(Shape s) {
            return s == Shape::POINTER || s == Shape::GRAB || s == Shape::GRABBING;
        }
    }

    std::optional<Shape> shapeFromName(std::string_view name) {
        for (auto const& n : NAMES)
            if (name == n.name)
                return n.shape;
        return std::nullopt;
    }

    const char* shapeName(Shape s) {
        return s < Shape::COUNT ? SHAPE_NAMES[static_cast<int>(s)] : "?";
    }

    std::vector<std::pair<std::string, Shape>> allShapeNames() {
        std::vector<std::pair<std::string, Shape>> out;
        for (auto const& n : NAMES)
            out.emplace_back(n.name, n.shape);
        return out;
    }

    // ----------------------------------------------------------------------
    // canvas

    Engine::Engine(const Settings& s) : m_set(s) {
        allocate();
    }

    void Engine::configure(const Settings& s) {
        const bool REALLOC = s.cursorSize != m_set.cursorSize || s.scale != m_set.scale || s.glyphScale != m_set.glyphScale;
        m_set              = s;
        if (REALLOC)
            allocate();
    }

    void Engine::allocate() {
        float       size  = std::clamp(m_set.cursorSize, 8.F, 256.F);
        const float scale = std::clamp(m_set.scale, 0.5F, 4.F);
        const float GS    = std::clamp(m_set.glyphScale, 0.5F, 3.F);
        for (int pass = 0; pass < 8; ++pass) {
            m_U = size / 24.F * GS;
            m_L = CANVAS * m_U;
            if (m_L * scale <= 256.F)
                break;
            size *= 256.F / (m_L * scale) * 0.98F; // the hardware cursor plane tops out at 256 px
        }
        m_P = std::max(8, static_cast<int>(std::ceil(m_L * scale)));
        m_L = static_cast<float>(m_P) / scale;
        m_D.assign(static_cast<size_t>(m_P) * m_P, 1e3F);
        m_T.assign(static_cast<size_t>(m_P) * m_P, -1.F);
    }

    bool Engine::arrowClass(Shape s) const {
        return info(s).arrowClass;
    }

    float Engine::upx() const {
        return m_U * std::clamp(m_set.scale, 0.5F, 4.F);
    }

    V2 Engine::originPx() const {
        if (arrowClass(m_shape)) {
            const float H = std::round(BEFORE * upx());
            return {H, H};
        }
        const float C = std::round(m_P * 0.5F);
        return {C, C};
    }

    V2 Engine::hotspot() const {
        const float S = std::clamp(m_set.scale, 0.5F, 4.F);
        const V2    O = originPx();
        return {O.x / S, O.y / S};
    }

    V2 Engine::core() const {
        return info(m_shape).core;
    }

    // ----------------------------------------------------------------------
    // the field

    V2 Engine::deform(V2 p) const {
        // visual = reveal(squash(stretch(lag(src)))): undo them outside-in.
        // Every step is anchored at the origin, the hotspot.
        V2          q = p;
        const float R = arrowClass(m_shape) ? 17.F : 11.F;
        const float w = smooth(0.F, R, len(q));
        q             = {q.x - m_J.x * w, q.y - m_J.y * w};

        if (m_stretch > 0.002F) {
            const float s  = 1.F + m_stretch;
            const V2    n  = m_dir;
            const float a  = dot(q, n) / s;
            const float b  = (n.x * q.y - n.y * q.x) * std::sqrt(s);
            q              = {n.x * a - n.y * b, n.y * a + n.x * b};
        }

        const float sq = std::clamp(m_sq, -1.2F, 1.6F);
        const float sx = std::clamp(1.F + 0.09F * sq, 0.8F, 1.25F);
        const float sy = std::clamp(1.F - 0.15F * sq, 0.72F, 1.25F);
        q              = {q.x / sx, q.y / sy};

        const float rv = std::max(0.04F, m_reveal);
        return {q.x / rv, q.y / rv};
    }

    float Engine::geom(Shape s, V2 q, float& tint) const {
        switch (s) {
            case Shape::ARROW: return arrow(q);
            case Shape::POINTER: {
                float f = capsule(q, {0.F, 2.6F}, {0.F, 11.5F}, 2.3F);
                f       = std::min(f, capsule(q, {4.9F, 8.4F}, {4.9F, 13.0F}, 2.15F));
                f       = std::min(f, capsule(q, {9.0F, 9.6F}, {9.0F, 13.5F}, 2.0F));
                f       = std::min(f, capsule(q, {12.6F, 11.0F}, {12.6F, 14.6F}, 1.8F));
                const float palm  = roundBox(q, {5.6F, 17.0F}, {8.0F, 5.4F}, 4.2F);
                const float thumb = capsule(q, {-2.0F, 16.6F}, {-5.6F, 12.0F}, 2.2F);
                float       d     = smin(smin(f, palm, 1.3F), thumb, 1.2F);
                if (m_hot > 0.02F) { // the "tap" marks of the concept, pulsing while hovering
                    const float PULSE = 0.5F + 0.5F * std::sin(TAU * 2.F * m_breath);
                    const float L     = m_hot * (1.0F + 0.7F * PULSE);
                    const float ANG[] = {-2.55F, -2.0F, -1.5F};
                    for (int i = 0; i < 3; ++i) {
                        const V2    n  = {std::cos(ANG[i]), std::sin(ANG[i])};
                        const float r0 = 4.1F + 0.3F * PULSE;
                        const V2    a  = {n.x * r0, 2.6F + n.y * r0}, b = {n.x * (r0 + L), 2.6F + n.y * (r0 + L)};
                        d              = std::min(d, capsule(q, a, b, 0.55F * m_hot));
                    }
                }
                return d;
            }
            case Shape::TEXT: {
                const float stem = capsule(q, {0.F, -7.6F}, {0.F, 7.6F}, 1.1F);
                const float top  = capsule(q, {-3.5F, -8.8F}, {3.5F, -8.8F}, 1.2F);
                const float bot  = capsule(q, {-3.5F, 8.8F}, {3.5F, 8.8F}, 1.2F);
                return smin(smin(stem, top, 1.6F), bot, 1.6F);
            }
            case Shape::VTEXT: {
                const V2 r = {q.y, q.x};
                return geom(Shape::TEXT, r, tint);
            }
            case Shape::WAIT: {
                // ten blobs on a ring: a swell runs round it, and the ring itself
                // creeps one slot per cycle so the loop is seamless
                float d = 1e3F, best = 1e3F;
                for (int i = 0; i < 10; ++i) {
                    const float th = TAU * (static_cast<float>(i) + m_spin) / 10.F;
                    const float k  = fract(th / TAU - m_spin);
                    const float sw = std::pow(std::sin(3.14159265F * k), 3.F);
                    const float r  = 1.0F + 1.2F * sw;
                    const float c  = circle(q, {7.2F * std::cos(th), 7.2F * std::sin(th)}, r);
                    if (c < best) {
                        best = c;
                        tint = 0.5F + 0.5F * std::cos(5.F * th);
                    }
                    d = i == 0 ? c : smin(d, c, 1.1F);
                }
                return d;
            }
            case Shape::PROGRESS: {
                float d = arrow(q);
                float m = 1e3F;
                for (int i = 0; i < 7; ++i) {
                    const float th = TAU * (static_cast<float>(i) + m_spin) / 7.F;
                    const float k  = fract(th / TAU - m_spin);
                    const float r  = 0.5F + 0.75F * std::pow(std::sin(3.14159265F * k), 3.F);
                    const float c  = circle(q, {17.6F + 3.4F * std::cos(th), 21.4F + 3.4F * std::sin(th)}, r);
                    m              = i == 0 ? c : smin(m, c, 0.7F);
                }
                if (m < d)
                    tint = 1.F;
                return smin(d, m, 0.8F);
            }
            case Shape::CROSSHAIR: {
                float arms = 1e3F;
                for (int i = 0; i < 4; ++i) {
                    const V2 n = {std::cos(i * TAU / 4.F), std::sin(i * TAU / 4.F)};
                    arms       = std::min(arms, smin(capsule(q, {n.x * 3.4F, n.y * 3.4F}, {n.x * 9.6F, n.y * 9.6F}, 0.95F), circle(q, {n.x * 10.4F, n.y * 10.4F}, 1.55F), 1.0F));
                }
                const float rg = ring(q, {}, 2.15F, 0.62F);
                return std::min(smin(arms, rg, 0.9F), circle(q, {}, 0.42F));
            }
            case Shape::MOVE: {
                float d = circle(q, {}, 2.4F);
                for (int i = 0; i < 4; ++i) {
                    const V2    r     = rot(q, i * TAU / 4.F);
                    const float shaft = capsule(r, {0.F, 0.F}, {8.2F, 0.F}, 1.25F);
                    const V2    TRI[] = {{12.3F, 0.F}, {8.2F, 3.1F}, {8.2F, -3.1F}};
                    d                 = smin(d, smin(shaft, poly(r, TRI) - 0.7F, 0.9F), 1.0F);
                }
                return d;
            }
            case Shape::GRAB: return openHand(q);
            case Shape::GRABBING: return fist(q);
            case Shape::NOT_ALLOWED: return smin(ring(q, {}, 7.4F, 1.35F), capsule(q, {-5.1F, -5.1F}, {5.1F, 5.1F}, 1.25F), 0.8F);
            case Shape::HELP:
            case Shape::COPY:
            case Shape::ALIAS: {
                const float b = circle(q, {17.4F, 21.6F}, 4.1F);
                if (b < arrow(q))
                    tint = 1.F;
                return smin(arrow(q), b, 1.6F);
            }
            case Shape::CONTEXT_MENU: {
                const float b = roundBox(q, {18.0F, 21.6F}, {3.6F, 3.9F}, 1.4F);
                if (b < arrow(q))
                    tint = 1.F;
                return smin(arrow(q), b, 1.6F);
            }
            case Shape::CELL: return smin(capsule(q, {-7.0F, 0.F}, {7.0F, 0.F}, 2.1F), capsule(q, {0.F, -7.0F}, {0.F, 7.0F}, 2.1F), 1.4F);
            case Shape::ZOOM_IN:
            case Shape::ZOOM_OUT: {
                float d = smin(ring(q, {}, 5.3F, 1.15F), capsule(q, {4.6F, 4.6F}, {9.6F, 9.6F}, 1.75F), 1.2F);
                d       = std::min(d, capsule(q, {-2.4F, 0.F}, {2.4F, 0.F}, 0.75F));
                if (s == Shape::ZOOM_IN)
                    d = std::min(d, capsule(q, {0.F, -2.4F}, {0.F, 2.4F}, 0.75F));
                return d;
            }
            case Shape::RESIZE_EW: return dblArrow(q, 11.6F);
            case Shape::RESIZE_NS: return dblArrow(rot(q, TAU / 4.F), 11.6F);
            case Shape::RESIZE_NWSE: return dblArrow(rot(q, TAU / 8.F), 10.8F);
            case Shape::RESIZE_NESW: return dblArrow(rot(q, -TAU / 8.F), 10.8F);
            case Shape::COL_RESIZE: return smin(dblArrow(q, 11.6F), capsule(q, {0.F, -6.6F}, {0.F, 6.6F}, 1.05F), 1.0F);
            case Shape::ROW_RESIZE: {
                const V2 r = rot(q, TAU / 4.F);
                return smin(dblArrow(r, 11.6F), capsule(r, {0.F, -6.6F}, {0.F, 6.6F}, 1.05F), 1.0F);
            }
            default: return arrow(q);
        }
    }

    float Engine::drips(Shape s, V2 q) const {
        float d = 1e3F;
        if (!m_set.drips)
            return d;
        for (auto const& dr : info(s).drips) {
            if (std::abs(q.x - dr.x) > 3.F || q.y < dr.y - 3.F || q.y > dr.y + dr.len + 9.F)
                continue;
            const float c   = fract(m_drip + dr.ph);
            const float top = dr.y - 0.9F;
            float       L = 0.F, rb = 0.F, dropY = 0.F, dropR = 0.F;
            if (c < 0.72F) { // swelling
                const float e = ease(c / 0.72F);
                L             = dr.len * e;
                rb            = dr.r * (0.65F + 0.5F * e);
            } else { // pinched off: the drop falls and fades, the stem pulls back
                const float u   = (c - 0.72F) / 0.28F;
                const float rbE = dr.r * 1.15F;
                L               = dr.len * (1.F - smooth(0.F, 0.5F, u));
                rb              = rbE * (1.F - 0.45F * smooth(0.F, 0.5F, u));
                dropY           = dr.y + dr.len + 0.8F * u + 4.2F * u * u;
                dropR           = rbE * (1.F - u * u) * (1.F - 0.25F * u);
                if (dropR < 0.42F) // too small to read as goo: gone, not a speck of outline
                    dropR = 0.F;
            }
            float dd = unevenCapsule({q.x - dr.x, q.y - top}, dr.r * 0.72F, rb, dr.y + L - top);
            if (dropR > 0.04F)
                dd = smin(dd, circle(q, {dr.x, dropY}, dropR), 0.55F);
            d = std::min(d, dd);
        }
        return d;
    }

    float Engine::body(Shape s, V2 q, float& tint) const {
        const float g = geom(s, q, tint);
        const float d = drips(s, q);
        return d < 1e2F ? smin(g, d, 1.1F) : g;
    }

    float Engine::field(V2 p, float& tint) const {
        const V2 q = deform(p);
        tint       = -1.F;
        float d    = body(m_shape, q, tint);
        if (m_morph < 1.F) { // shapes melt into each other
            float       t2 = -1.F;
            const float d2 = body(m_prev, q, t2);
            const float k  = ease(m_morph);
            d              = d2 + (d - d2) * k;
            if (k < 0.5F)
                tint = t2;
        }

        // the living surface: breathing and travelling ripples, calm at the hotspot
        const float r   = len(q);
        const float att = arrowClass(m_shape) ? smooth(1.0F, 6.5F, r) : smooth(1.6F, 5.0F, r);
        if (att > 0.F) {
            const float W   = std::clamp(m_set.wobble, 0.F, 2.F);
            const float amp = 0.13F * W * (1.F + 0.45F * m_hot + 0.6F * m_charge);
            const float a   = TAU * m_wave;
            float       w   = amp * (std::sin(0.55F * q.x + 0.4F * q.y + a) + 0.7F * std::sin(0.62F * q.y - 0.3F * q.x - 2.F * a + 1.3F));
            w -= 0.17F * W * std::sin(TAU * m_breath);
            if (m_charge > 0.F) { // tension: a fine tremble
                const float t = static_cast<float>(std::fmod(m_time, 1000.0));
                w += 0.16F * m_charge * std::sin(9.1F * q.x + 57.F * t) * std::sin(8.3F * q.y - 49.F * t);
            }
            d += w * att;
        }
        d *= std::max(0.04F, m_reveal);

        // loose goo: droplets and splash rings, melting into the body
        for (auto const& dr : m_drops) {
            if (dr.delay > 0.F)
                continue;
            const float u  = dr.age / dr.life;
            const float rr = dr.r * (1.F - u * u * u);
            if (rr < 0.36F)
                continue;
            if (std::abs(p.x - dr.p.x) > rr + 2.F || std::abs(p.y - dr.p.y) > rr + 2.F)
                continue;
            const float dd = circle(p, dr.p, rr);
            if (dd < d)
                tint = dr.tint;
            d = smin(d, dd, 1.0F);
        }
        return d;
    }

    float Engine::ink(Shape s, V2 q) const {
        switch (s) {
            case Shape::HELP: {
                const V2 P[] = {{16.0F, 20.4F}, {16.4F, 19.3F}, {17.5F, 18.9F}, {18.6F, 19.5F}, {18.6F, 20.6F}, {17.5F, 21.5F}, {17.5F, 22.5F}};
                float    d   = circle(q, {17.5F, 24.1F}, 0.62F);
                for (int i = 0; i + 1 < 7; ++i)
                    d = std::min(d, capsule(q, P[i], P[i + 1], 0.48F));
                return d;
            }
            case Shape::COPY: return std::min(capsule(q, {15.3F, 21.6F}, {19.5F, 21.6F}, 0.55F), capsule(q, {17.4F, 19.5F}, {17.4F, 23.7F}, 0.55F));
            case Shape::ALIAS: {
                float d = capsule(q, {15.6F, 23.4F}, {19.0F, 20.0F}, 0.5F);
                d       = std::min(d, capsule(q, {19.0F, 20.0F}, {16.9F, 20.0F}, 0.5F));
                return std::min(d, capsule(q, {19.0F, 20.0F}, {19.0F, 22.1F}, 0.5F));
            }
            case Shape::CONTEXT_MENU: {
                float d = 1e3F;
                for (int i = 0; i < 3; ++i)
                    d = std::min(d, capsule(q, {16.2F, 19.9F + 1.75F * i}, {19.8F, 19.9F + 1.75F * i}, 0.4F));
                return d;
            }
            default: return 1e3F;
        }
    }

    float Engine::patches(V2 q) const {
        const float a = TAU * m_flow;
        return std::sin(0.42F * q.x + 1.3F * std::sin(0.36F * q.y + a) + a) + std::sin(0.39F * q.y - 1.2F * std::sin(0.31F * q.x - a) - a + 2.1F) +
            0.55F * std::sin(0.23F * (q.x - q.y) + 2.F * a + 0.7F);
    }

    // ----------------------------------------------------------------------
    // simulation

    float Engine::rnd(float a, float b) {
        return std::uniform_real_distribution<float>(a, b)(m_rng);
    }

    void Engine::splash(V2 at, int n, float speed, float tint, float up) {
        if (!m_set.particles)
            return;
        for (int i = 0; i < n && m_drops.size() < 72; ++i) {
            const float ang = up > 0.F ? rnd(-3.14159F * 0.95F, -3.14159F * 0.05F) : rnd(0.F, TAU);
            const float sp  = speed * rnd(0.55F, 1.2F);
            m_drops.push_back({.p     = {at.x + std::cos(ang) * 0.8F, at.y + std::sin(ang) * 0.8F},
                               .v     = {std::cos(ang) * sp, std::sin(ang) * sp},
                               .r     = rnd(0.7F, 1.15F),
                               .life  = rnd(0.38F, 0.6F),
                               .tint  = tint,
                               .delay = rnd(0.F, 0.03F)});
        }
    }

    void Engine::onEvent(const Event& e) {
        const bool  FX  = m_set.clickEffects && m_set.fx > 0.F;
        const float STR = std::clamp(m_set.fx, 0.F, 2.F);
        switch (e.kind) {
            case Ev::PRESS: {
                m_pressed++;
                if (!FX)
                    break;
                const float tint = e.button == 1 ? 1.F : e.button == 2 ? 0.5F : -1.F;
                m_sqV += 5.F * STR;
                m_ripples.push_back({.life = 0.38F, .r0 = 0.4F, .r1 = (e.button == 1 ? 7.F : 5.6F) * std::sqrt(STR), .w0 = 0.75F, .tint = tint});
                if (e.button == 2)
                    m_ripples.push_back({.life = 0.38F, .r0 = 0.4F, .r1 = 8.F * std::sqrt(STR), .w0 = 0.5F, .delay = 0.07F, .tint = 1.F});
                splash({0.F, 0.F}, static_cast<int>(6 * STR) + (e.button == 1 ? 3 : 0), 26.F, tint);
                break;
            }
            case Ev::RELEASE: {
                m_pressed = std::max(0, m_pressed - 1);
                if (!FX)
                    break;
                const float c = m_charge;
                m_sqV -= (6.F + 14.F * c) * STR; // elastic recovery: it overshoots and wobbles
                const V2 C = core();
                splash(C, static_cast<int>((2 + 11 * c) * STR), 16.F + 26.F * c, -1.F, 0.F);
                if (c > 0.15F)
                    m_ripples.push_back({.c = C, .life = 0.45F, .r0 = 1.F, .r1 = 4.F + 7.F * c, .w0 = 0.5F + 0.4F * c, .tint = 1.F, .world = false});
                m_charge *= 0.3F;
                break;
            }
            case Ev::SCROLL: {
                if (!FX)
                    break;
                m_JV.x += e.x * 22.F * STR;
                m_JV.y += e.y * 22.F * STR;
                m_sqV += 2.F * STR;
                if (m_ripples.size() < 8)
                    m_ripples.push_back({.life = 0.3F, .r0 = 0.3F, .r1 = 3.6F, .w0 = 0.45F});
                break;
            }
            case Ev::GUST:
                m_JV.x += e.x * 45.F * STR;
                if (m_set.particles)
                    for (int i = 0; i < 3; ++i)
                        m_drops.push_back({.p = core(), .v = {e.x * rnd(18.F, 30.F), rnd(-14.F, -4.F)}, .r = rnd(0.5F, 0.8F), .life = 0.5F, .world = true});
                break;
            case Ev::WINDOW_OPEN:
                m_sqV -= 5.F * STR;
                m_ripples.push_back({.c = core(), .life = 0.5F, .r0 = 1.F, .r1 = 10.F, .w0 = 0.6F, .tint = 1.F, .world = false});
                break;
            case Ev::WINDOW_CLOSE: splash(core(), static_cast<int>(6 * STR), 18.F, -1.F, 0.F); break;
            case Ev::URGENT: m_urgent = 2.4F; break;
            case Ev::SUBMAP: m_submap = e.x > 0.F; break;
            case Ev::IGNITE:
                if (e.x > 0.F) {
                    m_reveal = 0.05F;
                    m_revV   = 0.F;
                    splash(core(), 7, 20.F, -1.F, 0.F);
                }
                break;
        }
    }

    void Engine::step(const FrameInput& in) {
        const float dt = std::clamp(in.dt, 1e-4F, 0.05F);
        m_time += dt;

        if (in.shape != m_shape) {
            const bool WASHOVER = hoverShape(m_shape);
            if (m_morph >= 0.5F)
                m_prev = m_shape;
            m_shape = in.shape;
            m_morph = 0.F;
            if (hoverShape(m_shape) && !WASHOVER && m_set.fx > 0.F) {
                m_sqV -= 7.F; // a gooey pop into the hand
                if (m_set.clickEffects)
                    m_ripples.push_back({.c = {5.F, 14.F}, .life = 0.35F, .r0 = 2.F, .r1 = 11.F, .w0 = 0.45F, .tint = 1.F, .world = false});
            }
        }
        m_morph = std::min(1.F, m_morph + dt / 0.2F);

        const float HT = hoverShape(m_shape) ? 1.F : 0.F;
        m_hot += (HT - m_hot) * std::min(1.F, dt * 7.F);
        if (std::abs(HT - m_hot) < 0.003F)
            m_hot = HT;

        for (auto const& e : in.events)
            onEvent(e);

        // idle phases (cycles). Hover doubles the churn: still a whole number per loop.
        const float BOOST = 1.F + m_hot + 1.5F * m_charge;
        auto        adv   = [&](float& ph, float perLoop) { ph = fract(ph + dt * perLoop / LOOP); };
        adv(m_flow, BOOST);
        adv(m_wave, 2.F * BOOST);
        adv(m_breath, 2.F * (1.F + m_hot));
        adv(m_drip, 1.F);
        adv(m_bub, BOOST);
        adv(m_spin, 2.F);

        // motion
        const V2 MU = {in.moved.x / m_U, in.moved.y / m_U}; // u
        {
            const V2    VI = {MU.x / dt, MU.y / dt};
            const float a  = 1.F - std::exp(-dt / 0.05F);
            m_vel          = {m_vel.x + (VI.x - m_vel.x) * a, m_vel.y + (VI.y - m_vel.y) * a};
        }
        const float SPEED = len(m_vel);
        if (SPEED > 2.F)
            m_dir = {m_vel.x / SPEED, m_vel.y / SPEED};
        m_dragging      = m_pressed > 0 && SPEED > 30.F;
        const float MOT = std::clamp(m_set.motion, 0.F, 3.F);
        const float DRG = m_dragging ? 1.6F : 1.F;
        {
            const float st = MOT * 0.36F * clamp01(SPEED / 900.F) * DRG;
            m_stretch += (st - m_stretch) * (1.F - std::exp(-dt / 0.06F));
        }

        // springs, substepped: jelly lag, press squash, reveal
        V2 T = {-m_vel.x * 0.011F * MOT * DRG, -m_vel.y * 0.011F * MOT * DRG};
        {
            const float L = len(T), MAX = 5.5F * DRG;
            if (L > MAX)
                T = {T.x * MAX / L, T.y * MAX / L};
        }
        const float SQT   = m_pressed > 0 && m_set.clickEffects ? 1.F + 0.25F * m_charge : 0.F;
        const int   STEPS = std::max(1, static_cast<int>(std::ceil(dt / 0.004F)));
        const float h     = dt / STEPS;
        for (int i = 0; i < STEPS; ++i) {
            constexpr float WJ = 17.F, ZJ = 0.28F;
            m_JV.x += (WJ * WJ * (T.x - m_J.x) - 2.F * ZJ * WJ * m_JV.x) * h;
            m_JV.y += (WJ * WJ * (T.y - m_J.y) - 2.F * ZJ * WJ * m_JV.y) * h;
            m_J.x += m_JV.x * h;
            m_J.y += m_JV.y * h;
            constexpr float WS = 24.F, ZS = 0.26F;
            m_sqV += (WS * WS * (SQT - m_sq) - 2.F * ZS * WS * m_sqV) * h;
            m_sq += m_sqV * h;
            constexpr float WR = 15.F, ZR = 0.36F;
            m_revV += (WR * WR * (1.F - m_reveal) - 2.F * ZR * WR * m_revV) * h;
            m_reveal += m_revV * h;
        }
        {
            const float L = len(m_J);
            if (L > 9.F)
                m_J = {m_J.x * 9.F / L, m_J.y * 9.F / L};
        }

        // hold: tension builds and goo is drawn in
        if (m_pressed > 0 && m_set.clickEffects)
            m_charge = std::min(1.F, m_charge + dt / 1.1F);
        else
            m_charge = std::max(0.F, m_charge - dt * 2.5F);
        if (m_pressed > 0 && m_charge > 0.12F && m_set.particles && m_set.clickEffects && m_set.fx > 0.F) {
            m_gatherT -= dt;
            if (m_gatherT <= 0.F && m_drops.size() < 72) {
                const float ang = rnd(0.F, TAU), R = rnd(7.5F, 10.F);
                const V2    C   = core();
                m_drops.push_back({.p = {C.x + std::cos(ang) * R, C.y + std::sin(ang) * R}, .r = rnd(0.55F, 0.95F), .life = 0.7F, .tint = 1.F, .world = false, .gather = true});
                m_gatherT = 0.075F - 0.035F * m_charge;
            }
        }

        // loose goo
        const V2 C = core();
        for (auto& d : m_drops) {
            if (d.delay > 0.F) {
                d.delay -= dt;
                if (d.world)
                    d.p = {d.p.x - MU.x, d.p.y - MU.y};
                continue;
            }
            d.age += dt;
            if (d.world)
                d.p = {d.p.x - MU.x, d.p.y - MU.y};
            if (d.gather) {
                const V2 to = sub(C, d.p);
                d.v.x += (to.x * 70.F - d.v.x * 8.F) * dt;
                d.v.y += (to.y * 70.F - d.v.y * 8.F) * dt;
                if (len(to) < 1.2F)
                    d.age = d.life;
            } else {
                d.v.y += 70.F * d.grav * dt;
                const float k = std::exp(-1.2F * dt);
                d.v           = {d.v.x * k, d.v.y * k};
            }
            d.p = {d.p.x + d.v.x * dt, d.p.y + d.v.y * dt};
        }
        const float LIM = CANVAS;
        std::erase_if(m_drops, [&](const Drop& d) { return d.age >= d.life || std::abs(d.p.x) > LIM || std::abs(d.p.y) > LIM; });
        for (auto& r : m_ripples) {
            r.age += dt;
            if (r.world)
                r.c = {r.c.x - MU.x, r.c.y - MU.y};
        }
        std::erase_if(m_ripples, [](const Ripple& r) { return r.age - r.delay >= r.life; });

        // fast motion sheds droplets off the trailing side
        if (m_set.particles && MOT > 0.F && m_set.fx > 0.F && SPEED > 150.F) {
            m_shedT += dt * std::min(28.F, (SPEED - 150.F) / 32.F) * DRG * std::clamp(m_set.fx, 0.F, 2.F);
            while (m_shedT >= 1.F && m_drops.size() < 72) {
                m_shedT -= 1.F;
                const V2    n = {-m_dir.x, -m_dir.y};
                const float j = rnd(-3.F, 3.F);
                m_drops.push_back({.p    = {C.x + n.x * rnd(3.F, 6.F) - n.y * j, C.y + n.y * rnd(3.F, 6.F) + n.x * j},
                                   .v    = {n.x * SPEED * 0.03F + rnd(-6.F, 6.F), n.y * SPEED * 0.03F + rnd(-8.F, 2.F)},
                                   .r    = rnd(0.5F, 1.0F),
                                   .life = rnd(0.35F, 0.55F)});
            }
            m_shedT = std::min(m_shedT, 1.F);
        }

        // at rest a droplet now and then hops off the top and falls back in
        if (m_set.ambient && m_set.particles && m_set.fx > 0.F) {
            m_nextHop -= dt;
            if (m_nextHop <= 0.F) {
                m_nextHop = rnd(1.3F, 3.0F);
                if (SPEED < 60.F && m_pressed == 0 && m_shape != Shape::WAIT)
                    m_drops.push_back({.p = {C.x + rnd(-2.F, 2.F), C.y - rnd(1.F, 3.F)}, .v = {rnd(-4.F, 4.F), -rnd(15.F, 20.F)}, .r = rnd(0.55F, 0.8F), .life = 0.62F, .world = false});
            }
        }

        m_urgent = std::max(0.F, m_urgent - dt);
        m_submapK += ((m_submap ? 1.F : 0.F) - m_submapK) * std::min(1.F, dt * 6.F);
    }

    // ----------------------------------------------------------------------
    // rendering

    void Engine::render(uint8_t* out, int stride) {
        const int   P = m_P;
        const float K = upx();
        const V2    O = originPx();
        auto        G = [&](float x, float y) { return V2{(x - O.x) / K, (y - O.y) / K}; };

        // glow strength: hover, hold, submap, urgency
        const float FX    = std::clamp(m_set.fx, 0.F, 2.F);
        const float PULSE = 0.5F + 0.5F * std::sin(TAU * m_breath);
        const float URG   = m_urgent > 0.F ? std::min(1.F, m_urgent) * (0.5F + 0.5F * std::sin(static_cast<float>(m_time) * TAU * 2.F)) : 0.F;
        const float GLOW  = std::min(0.75F, FX * (0.26F * m_hot * (0.7F + 0.3F * PULSE) + 0.42F * m_charge + 0.22F * m_submapK) + 0.5F * URG);
        const Col   GLOWC = mix(mix(LIME, MINT, 0.35F + 0.4F * m_charge), AMBER, URG > 0.F ? clamp01(URG * 2.F) : 0.F);
        const float GLOWR = 2.4F * K;

        // pass 1: the field, buffer px. Tiles far from any edge take their centre's value.
        constexpr int TS     = 6;
        const float   MARGIN = 3.5F * K + 6.F;
        for (int ty = 0; ty < P; ty += TS)
            for (int tx = 0; tx < P; tx += TS) {
                const int   X1 = std::min(P, tx + TS), Y1 = std::min(P, ty + TS);
                float       tint;
                const float DC = field(G(0.5F * (tx + X1), 0.5F * (ty + Y1)), tint) * K;
                const float RR = 0.71F * TS + 1.F;
                if (DC > RR + MARGIN || DC < -(RR + 2.5F * K + 3.F)) {
                    for (int y = ty; y < Y1; ++y)
                        for (int x = tx; x < X1; ++x) {
                            m_D[static_cast<size_t>(y) * P + x] = DC;
                            m_T[static_cast<size_t>(y) * P + x] = tint;
                        }
                    continue;
                }
                for (int y = ty; y < Y1; ++y)
                    for (int x = tx; x < X1; ++x) {
                        const size_t i = static_cast<size_t>(y) * P + x;
                        m_D[i]         = field(G(x + 0.5F, y + 0.5F), m_T[i]) * K;
                    }
            }

        auto D = [&](float fx, float fy) { // bilinear, pixel centres
            const float gx = std::clamp(fx - 0.5F, 0.F, P - 1.001F), gy = std::clamp(fy - 0.5F, 0.F, P - 1.001F);
            const int   ix = static_cast<int>(gx), iy = static_cast<int>(gy);
            const float ax = gx - ix, ay = gy - iy;
            const float* r0 = &m_D[static_cast<size_t>(iy) * P + ix];
            const float* r1 = r0 + P;
            return (r0[0] * (1.F - ax) + r0[1] * ax) * (1.F - ay) + (r1[0] * (1.F - ax) + r1[1] * ax) * ay;
        };

        const float OW   = std::max(1.0F, 0.72F * K);                   // outline
        const V2    SHO  = {0.35F * K + 0.4F, 0.95F * K + 0.6F};        // drop shadow offset
        const V2    SDO  = {0.55F * K, 0.85F * K};                      // rim shade probe (lower right)
        const V2    HLO  = {-0.42F * K - 0.2F, -0.6F * K - 0.2F};       // light rim probe (upper left)
        const Info& INF  = info(m_shape);
        const float GLK  = ease(m_morph);
        const float TH   = 0.85F - 0.6F * m_hot - 0.5F * m_charge;       // patch threshold: hover is mintier
        const float CHG  = m_charge * (0.6F + 0.4F * std::sin(static_cast<float>(std::fmod(m_time, 1000.0)) * 18.F));

        // bubbles and gloss spots this frame
        struct Bub {
            V2    c;
            float r, a;
        };
        std::vector<Bub> bubs;
        for (int i = 0; i < INF.bubbles; ++i) {
            const float tr = fract(m_bub + hash(i, 2.F));
            const float x  = INF.b0.x + (INF.b1.x - INF.b0.x) * hash(i, 1.F) + 0.55F * std::sin(TAU * (2.F * m_bub + hash(i, 3.F)));
            const float y  = INF.b1.y - (INF.b1.y - INF.b0.y) * tr;
            bubs.push_back({{x, y}, 0.42F + 0.32F * hash(i, 4.F), smooth(0.F, 0.15F, tr) * smooth(1.F, 0.8F, tr) * GLK});
        }
        struct Gl {
            V2    c;
            float rx, ry, ang;
        };
        std::vector<Gl> gls;
        for (size_t i = 0; i < INF.gloss.size(); ++i) {
            const auto& g = INF.gloss[i];
            const float a = TAU * m_wave * 0.5F + static_cast<float>(i) * 1.7F;
            gls.push_back({{g.x + 0.28F * std::sin(TAU * m_breath + i), g.y + 0.35F * std::sin(TAU * m_flow + i * 2.F) + 0.1F * std::sin(a)}, g.rx, g.ry, g.ang});
        }

        struct RingNow {
            V2    c;
            float R, w, a, seed;
            Col   col;
        };
        std::vector<RingNow> rings;
        for (auto const& rp : m_ripples) {
            const float a = rp.age - rp.delay;
            if (a < 0.F)
                continue;
            const float u = a / rp.life;
            rings.push_back({rp.c, rp.r0 + (rp.r1 - rp.r0) * easeOut(u), std::max(0.2F, rp.w0 * std::pow(1.F - u, 0.8F)), (1.F - u * u) * (u < 0.1F ? u / 0.1F : 1.F),
                             rp.r1 * 3.1F, rp.tint < 0.F ? mix(LIME, MINT, 0.3F) : mix(LIME, MINT, rp.tint)});
        }

        for (int y = 0; y < P; ++y) {
            uint8_t* o = out + static_cast<size_t>(y) * stride;
            for (int x = 0; x < P; ++x, o += 4) {
                const size_t I  = static_cast<size_t>(y) * P + x;
                const float  DV = m_D[I];
                const float  fx = x + 0.5F, fy = y + 0.5F;
                float        R = 0.F, Gc = 0.F, B = 0.F, A = 0.F; // premultiplied
                auto         over = [&](Col c, float a) {
                    if (a <= 0.F)
                        return;
                    R  = c.r * a + R * (1.F - a);
                    Gc = c.g * a + Gc * (1.F - a);
                    B  = c.b * a + B * (1.F - a);
                    A  = a + A * (1.F - a);
                };

                if (DV > MARGIN + 4.F && GLOW <= 0.F && rings.empty()) {
                    // nothing but maybe the shadow
                    const float DS = D(fx - SHO.x, fy - SHO.y);
                    if (DS > 2.F * K + 2.F) {
                        o[0] = o[1] = o[2] = o[3] = 0;
                        continue;
                    }
                }

                // glow halo
                if (GLOW > 0.F && DV > 0.F)
                    over(GLOWC, GLOW * std::exp(-DV / GLOWR) * 0.8F);
                // soft drop shadow
                {
                    const float DS = D(fx - SHO.x, fy - SHO.y);
                    over(SHADOW, 0.36F * (1.F - smooth(-1.2F, 1.2F + 0.7F * K, DS)));
                }
                // splash rings: translucent goo waves behind the body, wavy like a crown
                for (auto const& rw : rings) {
                    const V2    g  = G(fx, fy);
                    const V2    dv = sub(g, rw.c);
                    const float dl = len(dv);
                    if (std::abs(dl - rw.R) > rw.w + 2.F)
                        continue;
                    const float th = std::atan2(dv.y, dv.x);
                    const float w  = rw.w * (0.72F + 0.28F * std::sin(7.F * th + rw.seed));
                    const float dr = (std::abs(dl - rw.R) - w) * K;
                    over(OUTLINE, 0.55F * rw.a * clamp01(0.5F - (dr - OW * 0.8F)));
                    over(rw.col, rw.a * clamp01(0.5F - dr));
                }
                // outline
                over(OUTLINE, clamp01(0.5F - (DV - OW)));

                const float CB = clamp01(0.5F - DV);
                if (CB > 0.F) {
                    const V2    q    = deform(G(fx, fy));
                    const float tint = m_T[I];
                    Col         c;
                    if (tint < 0.F)
                        c = mix(LIME, MINT, smooth(TH - 0.14F, TH + 0.14F, patches(q)));
                    else
                        c = mix(LIME, MINT, tint);
                    // flat rim shading: darker where the edge is just below / right,
                    // a pale line where it is just above / left
                    const float S = smooth(-0.5F, 0.5F, D(fx + SDO.x, fy + SDO.y));
                    c             = mix(c, mul(c, SHADEMUL), 0.72F * S);
                    const float H = smooth(-0.5F, 0.5F, D(fx + HLO.x, fy + HLO.y)) * (1.F - S);
                    c             = mix(c, PALE, 0.6F * H);

                    const float DEEP = clamp01((-DV - 0.5F) / 1.2F); // away from the edge
                    for (auto const& g : gls) {
                        const V2    r  = rot(sub(q, g.c), g.ang);
                        const float e  = len({r.x / g.rx, r.y / g.ry});
                        const float ga = clamp01((1.F - e) * std::min(g.rx, g.ry) * K + 0.5F) * DEEP * GLK;
                        c              = mix(c, GLOSS, 0.92F * ga);
                    }
                    for (auto const& b : bubs) {
                        if (b.a <= 0.F)
                            continue;
                        const float dist = len(sub(q, b.c));
                        if (dist > b.r + 1.F)
                            continue;
                        const float mask = clamp01((-DV - (b.r + 0.5F) * K) / (0.8F * K)) * b.a;
                        const float rimA = clamp01(0.5F - (std::abs(dist - b.r) - 0.16F) * K) * 0.8F;
                        const float inA  = clamp01(0.5F - (dist - b.r) * K) * 0.2F;
                        const float spec = clamp01(0.5F - (len(sub(q, {b.c.x - 0.32F * b.r, b.c.y - 0.32F * b.r})) - 0.2F * b.r) * K);
                        c                = mix(c, PALE, mask * std::max(rimA, inA));
                        c                = mix(c, GLOSS, mask * spec);
                    }
                    if (CHG > 0.F)
                        c = mix(c, CHARGE, 0.3F * CHG);
                    if (URG > 0.F)
                        c = mix(c, AMBER, 0.3F * URG);
                    if (INF.ink) {
                        const float di = ink(m_shape, q) * K;
                        c              = mix(c, OUTLINE, clamp01(0.5F - di) * GLK);
                    }
                    over(c, CB);
                }

                const float AA = clamp01(A);
                o[0]           = static_cast<uint8_t>(std::min(B, AA) * 255.F + 0.5F);
                o[1]           = static_cast<uint8_t>(std::min(Gc, AA) * 255.F + 0.5F);
                o[2]           = static_cast<uint8_t>(std::min(R, AA) * 255.F + 0.5F);
                o[3]           = static_cast<uint8_t>(AA * 255.F + 0.5F);
            }
        }
    }

    float Engine::desiredFps(float maxFps) const {
        const float SQT  = m_pressed > 0 ? 1.F : 0.F;
        const bool  BUSY = !m_drops.empty() || !m_ripples.empty() || len(m_JV) > 0.3F || len(m_J) > 0.05F || std::abs(m_sqV) > 0.2F ||
            std::abs(m_sq - SQT) > 0.02F || m_reveal < 0.995F || m_morph < 1.F || (m_hot > 0.F && m_hot < 1.F) || m_charge > 0.F || m_urgent > 0.F ||
            m_stretch > 0.005F || len(m_vel) > 2.F;
        if (BUSY)
            return maxFps;
        // always alive: the slow churn looks smooth at 60
        return std::min(maxFps, 60.F);
    }

    std::string Engine::debug() const {
        return std::format("shape {} P {} L {:.1f} U {:.2f} hot {:.2f} charge {:.2f} sq {:.2f} J {:.2f},{:.2f} stretch {:.2f} drops {} ripples {} speed {:.0f}", shapeName(m_shape),
                           m_P, m_L, m_U, m_hot, m_charge, m_sq, m_J.x, m_J.y, m_stretch, m_drops.size(), m_ripples.size(), len(m_vel));
    }
}
