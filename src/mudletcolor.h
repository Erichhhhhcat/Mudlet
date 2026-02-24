#ifndef MUDLET_MUDLETCOLOR_H
#define MUDLET_MUDLETCOLOR_H

/***************************************************************************
 *   Copyright (C) 2024 by Mudlet Contributors                              *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.            *
 ***************************************************************************/

/**
 * @file mudletcolor.h
 * @brief MudletColor - A Qt-free color abstraction for libmudlet
 *
 * This struct provides a plain color representation that does not depend
 * on Qt GUI classes, enabling the core Mudlet functionality to be used
 * without requiring Qt Widgets/GUI.
 *
 * This is part of the libmudlet split effort (Issue #8030)
 */

#include <cstdint>

//mudlet

struct MudletColor
{
    //cpp

    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t alpha;

    // Default constructor - initializes to transparent black
    constexpr MudletColor() noexcept
    : red(0)
    , green(0)
    , blue(0)
    , alpha(255)
    {}

    // Constructor with RGB values
    constexpr MudletColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) noexcept
    : red(r)
    , green(g)
    , blue(b)
    , alpha(a)
    {}

    // Equality operators
    constexpr bool operator==(const MudletColor& other) const noexcept
    {
        return red == other.red
            && green == other.green
            && blue == other.blue
            && alpha == other.alpha;
    }

    constexpr bool operator!=(const MudletColor& other) const noexcept
    {
        return !(*this == other);
    }

    // Check if color is valid (not transparent)
    constexpr bool isValid() const noexcept
    {
        return alpha > 0;
    }

    // Get luminance value (perceived brightness)
    constexpr double luminance() const noexcept
    {
        // Using sRGB luminance formula
        return 0.299 * red + 0.587 * green + 0.114 * blue;
    }

    // Static factory methods for common colors
    static constexpr MudletColor black() noexcept { return {0, 0, 0, 255}; }
    static constexpr MudletColor white() noexcept { return {255, 255, 255, 255}; }
    static constexpr MudletColor red() noexcept { return {255, 0, 0, 255}; }
    static constexpr MudletColor green() noexcept { return {0, 255, 0, 255}; }
    static constexpr MudletColor blue() noexcept { return {0, 0, 255, 255}; }
    static constexpr MudletColor yellow() noexcept { return {255, 255, 0, 255}; }
    static constexpr MudletColor cyan() noexcept { return {0, 255, 255, 255}; }
    static constexpr MudletColor magenta() noexcept { return {255, 0, 255, 255}; }
    static constexpr MudletColor transparent() noexcept { return {0, 0, 0, 0}; }
};

#endif // MUDLET_MUDLETCOLOR_H
