/*
 Copyright (C) 2026 ReyondBroom contributors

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

#include "base/Preference.h"
#include "ui/PreferencePane.h"

#include <functional>
#include <utility>
#include <vector>

namespace tb::ui
{
/**
 * Settings for the ReyondBroom feature set: per-tool enable switches, view
 * helpers (Quake lighting preview, grid rotation) and vertex snapping.
 * Every option can also be toggled from menus/toolbars; this pane collects
 * them in one place so the two merged feature sets can be mixed freely.
 */
class ReyondToolsPreferencePane : public PreferencePane
{
  Q_OBJECT
private:
  struct Binding
  {
    std::function<void()> updateControl;
    std::function<void()> resetToDefault;
  };

  std::vector<Binding> m_bindings;

public:
  explicit ReyondToolsPreferencePane(QWidget* parent = nullptr);

private:
  void createGui();

  QWidget* boolField(const QString& label, Preference<bool>& preference);
  QWidget* floatField(
    Preference<float>& preference,
    double minimum,
    double maximum,
    int decimals,
    double step,
    const QString& suffix = {});

  bool canResetToDefaults() override;
  void doResetToDefaults() override;
  void updateControls() override;
  bool validate() override;
};

} // namespace tb::ui
