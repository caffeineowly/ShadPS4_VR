// SPDX-FileCopyrightText: Copyright 2026 Shadps4_vr contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#include <algorithm>
#include <array>
#include <cmath>

#include "core/vr/controller_cards.h"

namespace Core::Vr {

namespace {

struct Point {
    float x;
    float y;
};

struct Color {
    float r; ///< Linear light.
    float g;
    float b;
    float a;
};

float SegmentDistance(Point p, Point a, Point b) {
    const float abx = b.x - a.x;
    const float aby = b.y - a.y;
    const float t =
        std::clamp(((p.x - a.x) * abx + (p.y - a.y) * aby) / (abx * abx + aby * aby), 0.0f, 1.0f);
    return std::hypot(p.x - (a.x + t * abx), p.y - (a.y + t * aby));
}

bool InTriangle(Point p, Point a, Point b, Point c) {
    const auto side = [](Point p, Point a, Point b) {
        return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
    };
    const float ab = side(p, a, b);
    const float bc = side(p, b, c);
    const float ca = side(p, c, a);
    return (ab >= 0 && bc >= 0 && ca >= 0) || (ab <= 0 && bc <= 0 && ca <= 0);
}

/// What covers a point of a card (x, y from -1 to 1, y up), the topmost last.
Color Sample(bool buttons, bool diagonals, Point p) {
    Color out{};
    const auto over = [&](const Color& c, bool inside) {
        if (!inside) {
            return;
        }
        out.r = c.r * c.a + out.r * (1.0f - c.a);
        out.g = c.g * c.a + out.g * (1.0f - c.a);
        out.b = c.b * c.a + out.b * (1.0f - c.a);
        out.a = c.a + out.a * (1.0f - c.a);
    };
    const float from_middle = std::hypot(p.x, p.y);
    // The trackpad: dark, its rim and the lines between its parts lighter.
    over({0.01f, 0.01f, 0.012f, 0.8f}, from_middle <= 0.96f);
    over({0.35f, 0.35f, 0.38f, 1.0f}, std::abs(from_middle - 0.93f) <= 0.03f);
    // Between the four parts (the diagonals), or with diagonal zones around each of those
    // (lines 22.5 degrees off them: eight parts).
    float divider_distance =
        std::min(std::abs(p.x - p.y), std::abs(p.x + p.y)) / std::sqrt(2.0f);
    if (diagonals) {
        constexpr float Pi = 3.14159265f;
        const float turned = std::fmod(std::atan2(p.y, p.x) - Pi / 8.0f + 2.0f * Pi, Pi / 4.0f);
        divider_distance = from_middle * std::sin(std::min(turned, Pi / 4.0f - turned));
    }
    const bool on_divider =
        from_middle <= 0.9f && from_middle >= 0.18f && divider_distance <= 0.012f;
    over({0.2f, 0.2f, 0.22f, 0.9f}, on_divider);

    constexpr float At = 0.56f;   // how far from the middle the symbols are
    constexpr float Half = 0.2f;  // half a symbol's size
    constexpr float Line = 0.055f; // half a stroke's width
    if (!buttons) {
        // Arrows pointing out from the middle: the directional buttons.
        const Color white{0.85f, 0.85f, 0.85f, 1.0f};
        const std::array<Point, 4> directions{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};
        for (const Point d : directions) {
            const Point tip{d.x * (At + Half), d.y * (At + Half)};
            const Point base{d.x * (At - Half * 0.8f), d.y * (At - Half * 0.8f)};
            const Point across{-d.y * Half, d.x * Half};
            over(white, InTriangle(p, tip, {base.x + across.x, base.y + across.y},
                                   {base.x - across.x, base.y - across.y}));
        }
        return out;
    }
    // △ (green) at the top, ○ (red) right, ✕ (blue) at the bottom, □ (pink) left: the
    // PlayStation's colours.
    {
        const Point c{0.0f, At};
        const Point a{c.x, c.y + Half};
        const Point b{c.x + Half * 1.05f, c.y - Half * 0.75f};
        const Point d{c.x - Half * 1.05f, c.y - Half * 0.75f};
        const float distance =
            std::min({SegmentDistance(p, a, b), SegmentDistance(p, b, d), SegmentDistance(p, d, a)});
        over({0.15f, 0.75f, 0.55f, 1.0f}, distance <= Line);
    }
    {
        const Point c{At, 0.0f};
        over({0.95f, 0.2f, 0.25f, 1.0f},
             std::abs(std::hypot(p.x - c.x, p.y - c.y) - Half * 0.95f) <= Line);
    }
    {
        const Point c{0.0f, -At};
        const float h = Half * 0.85f;
        const float distance =
            std::min(SegmentDistance(p, {c.x - h, c.y - h}, {c.x + h, c.y + h}),
                     SegmentDistance(p, {c.x - h, c.y + h}, {c.x + h, c.y - h}));
        over({0.3f, 0.5f, 1.0f, 1.0f}, distance <= Line);
    }
    {
        const Point c{-At, 0.0f};
        const float h = Half * 0.8f;
        const float edge = std::max(std::abs(p.x - c.x), std::abs(p.y - c.y));
        over({0.95f, 0.45f, 0.75f, 1.0f}, std::abs(edge - h) <= Line);
    }
    return out;
}

u8 Encode(float linear) {
    linear = std::clamp(linear, 0.0f, 1.0f);
    const float encoded = linear <= 0.0031308f ? linear * 12.92f
                                               : 1.055f * std::pow(linear, 1.0f / 2.4f) - 0.055f;
    return static_cast<u8>(std::lround(encoded * 255.0f));
}

} // namespace

std::vector<u8> DrawControllerCards(u32 size, bool bgra, bool left_buttons, bool diagonals) {
    constexpr int Samples = 4; // a side: smooth edges
    const u32 width = size * 2;
    std::vector<u8> pixels(static_cast<size_t>(width) * size * 4);
    for (u32 row = 0; row < size; ++row) {
        for (u32 column = 0; column < width; ++column) {
            const bool right = column >= size;
            const u32 x = column % size;
            Color sum{};
            for (int sy = 0; sy < Samples; ++sy) {
                for (int sx = 0; sx < Samples; ++sx) {
                    const Point p{
                        (static_cast<float>(x) + (sx + 0.5f) / Samples) / size * 2.0f - 1.0f,
                        1.0f - (static_cast<float>(row) + (sy + 0.5f) / Samples) / size * 2.0f};
                    const Color c = Sample(right || left_buttons, diagonals, p);
                    // Premultiplied (Sample's colours are already weighted by their cover).
                    sum.r += c.r;
                    sum.g += c.g;
                    sum.b += c.b;
                    sum.a += c.a;
                }
            }
            constexpr float Weight = 1.0f / (Samples * Samples);
            u8* const out = &pixels[(static_cast<size_t>(row) * width + column) * 4];
            const u8 r = Encode(sum.r * Weight);
            const u8 b = Encode(sum.b * Weight);
            out[0] = bgra ? b : r;
            out[1] = Encode(sum.g * Weight);
            out[2] = bgra ? r : b;
            out[3] = static_cast<u8>(std::lround(std::clamp(sum.a * Weight, 0.0f, 1.0f) * 255.0f));
        }
    }
    return pixels;
}

} // namespace Core::Vr
