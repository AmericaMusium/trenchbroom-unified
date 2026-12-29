/*
 Copyright (C) 2026 Kristian Duske

 This file is part of TrenchBroom.

 TrenchBroom is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 TrenchBroom is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with TrenchBroom. If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include <QComboBox>

#include <algorithm>

#include <array>
#include <cmath>
#include <limits>
#include <optional>

namespace tb::ui
{

inline constexpr auto MaterialBrowserIconSizes = std::array{
  1.0f,
  1.5f,
  2.0f,
  2.5f,
  3.0f,
  3.5f,
  4.0f,
  4.5f,
  5.0f,
};

// Material browser layout metrics and responsive cell sizing.
inline constexpr float MaterialBrowserOuterMargin = 5.0f;
inline constexpr float MaterialBrowserCellMargin = 2.5f;
inline constexpr float MaterialBrowserGroupTitleHeight = 15.0f;
inline constexpr float GroupToggleButtonTextMargin = 4.0f;
inline constexpr float GroupToggleButtonWidth = 60.0f;
inline constexpr float GroupToggleButtonHorizontalMargin = 4.0f;
inline constexpr float GroupToggleButtonVerticalMargin = 2.0f;

/**
 * Returns the material cell width to use: the preferred width, clamped to a
 * sensible minimum and to the width actually available in the layout.
 */
inline float responsiveMaterialCellWidth(const float layoutWidth, const float preferredCellWidth)
{
  const auto minCellWidth = 64.0f;
  const auto availableWidth =
    std::max(layoutWidth - 2.0f * MaterialBrowserOuterMargin, minCellWidth);
  return std::clamp(preferredCellWidth, minCellWidth, availableWidth);
}

inline constexpr double WheelAnglePerStep = 120.0;
// High-resolution trackpads report pixel deltas; one wheel step is roughly half the
// angle units (two 30px events accumulate to a full step).
inline constexpr double WheelPixelsPerStep = 60.0;

/**
 * Returns the icon size corresponding to the given combo box index, or
 * std::nullopt if the index is out of bounds. Combo box items are populated
 * in the order of MaterialBrowserIconSizes.
 */
inline std::optional<float> iconSizeForComboIndex(const QComboBox* combo, const int index)
{
  if (combo == nullptr || index < 0 || index >= combo->count())
  {
    return std::nullopt;
  }
  const auto i = std::clamp(index, 0, int(MaterialBrowserIconSizes.size()) - 1);
  return MaterialBrowserIconSizes[size_t(i)];
}

/**
 * Steps the given icon size by the given number of steps through
 * MaterialBrowserIconSizes, clamped to the available range.
 */
inline float stepMaterialBrowserIconSize(const float size, const int steps)
{
  auto index = size_t{0};
  auto bestDistance = std::numeric_limits<float>::max();
  for (size_t i = 0; i < MaterialBrowserIconSizes.size(); ++i)
  {
    const auto distance = std::abs(MaterialBrowserIconSizes[i] - size);
    if (distance < bestDistance)
    {
      bestDistance = distance;
      index = i;
    }
  }
  const auto stepped =
    std::clamp(int(index) + steps, 0, int(MaterialBrowserIconSizes.size()) - 1);
  return MaterialBrowserIconSizes[size_t(stepped)];
}

} // namespace tb::ui
