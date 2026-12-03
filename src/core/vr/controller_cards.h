// SPDX-FileCopyrightText: Copyright 2026 Shadps4_vr contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <vector>

#include "common/types.h"

namespace Core::Vr {

/// The pictures shown on the headset's controllers where they have a trackpad instead of
/// buttons (Windows Mixed Reality), so that the player sees which part of it is which button:
/// the left controller's (the directional buttons) in the left half, the right one's (△ at the
/// top, ○ right, ✕ at the bottom, □ left) in the right half. `size` pixels square each, rows
/// from the top, 4 bytes a pixel (R, G, B, A, or B, G, R, A for `bgra`), sRGB encoded with
/// premultiplied alpha (transparent around the trackpad).
/// With `left_buttons` the left card shows the face buttons too; with `diagonals` the lines
/// between the parts mark the diagonal zones that press two buttons.
std::vector<u8> DrawControllerCards(u32 size, bool bgra, bool left_buttons = false,
                                    bool diagonals = false);

} // namespace Core::Vr
