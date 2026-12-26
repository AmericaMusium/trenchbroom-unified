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

#include "ui/ReyondToolsPreferencePane.h"

#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QSignalBlocker>
#include <QVBoxLayout>

#include "base/PreferenceManager.h"
#include "prefs/Preferences.h"
#include "ui/FormWithSectionsLayout.h"
#include "ui/PanelLayout.h"
#include "ui/QPathUtils.h"
#include "ui/ViewConstants.h"

namespace tb::ui
{
namespace
{

constexpr auto FieldWidth = 120;

} // namespace

ReyondToolsPreferencePane::ReyondToolsPreferencePane(QWidget* parent)
  : PreferencePane{parent}
{
  createGui();
}

QWidget* ReyondToolsPreferencePane::boolField(
  const QString& label, Preference<bool>& preference)
{
  auto* checkBox = new QCheckBox{label};
  checkBox->setProperty("preferenceSearchTerms", pathAsGenericQString(preference.path));

  connect(
    checkBox,
    &QCheckBox::checkStateChanged,
    this,
    [&preference](const Qt::CheckState state) {
      PreferenceManager::instance().set(preference, state == Qt::Checked);
    });
  m_bindings.push_back({
    [checkBox, &preference]() {
      const auto blocker = QSignalBlocker{checkBox};
      checkBox->setChecked(PreferenceManager::instance().getPendingValue(preference));
    },
    [&preference]() { PreferenceManager::instance().resetToDefault(preference); },
  });
  return checkBox;
}

QWidget* ReyondToolsPreferencePane::floatField(
  Preference<float>& preference,
  const double minimum,
  const double maximum,
  const int decimals,
  const double step,
  const QString& suffix)
{
  auto* spinBox = new QDoubleSpinBox{};
  spinBox->setRange(minimum, maximum);
  spinBox->setDecimals(decimals);
  spinBox->setSingleStep(step);
  spinBox->setSuffix(suffix);
  spinBox->setKeyboardTracking(false);
  spinBox->setMaximumWidth(FieldWidth);
  spinBox->setProperty("preferenceSearchTerms", pathAsGenericQString(preference.path));
  spinBox->setToolTip(pathAsQString(preference.path.filename()));

  connect(
    spinBox, &QDoubleSpinBox::valueChanged, this, [&preference](const double value) {
      PreferenceManager::instance().set(preference, static_cast<float>(value));
    });
  m_bindings.push_back({
    [spinBox, &preference]() {
      const auto blocker = QSignalBlocker{spinBox};
      spinBox->setValue(
        static_cast<double>(PreferenceManager::instance().getPendingValue(preference)));
    },
    [&preference]() { PreferenceManager::instance().resetToDefault(preference); },
  });
  return spinBox;
}

void ReyondToolsPreferencePane::createGui()
{
  auto* master = new FormWithSectionsLayout{};
  auto* tools = new FormWithSectionsLayout{};
  auto* modes = new FormWithSectionsLayout{};
  auto* view = new FormWithSectionsLayout{};

  master->addSection(tr("ReyondBroom features"));
  master->addRow(
    "",
    boolField(
      tr("Enable ReyondBroom tools"),
      Preferences::Tools::ReyondToolsEnabled));
  master->addRow(
    "",
    new QLabel{
      tr("Vertex auto-snap is toggled from the map window toolbar (\"Snap Int\").")});

  tools->addSection(tr("Tools"));
  tools->addRow(
    "",
    boolField(tr("Array tool"), Preferences::Tools::ArrayToolEnabled));
  tools->addRow(
    "",
    boolField(tr("Sculpt tool"), Preferences::Tools::SculptToolEnabled));
  tools->addRow(
    "",
    boolField(
      tr("Polygon cut and spawn brush tools"),
      Preferences::Tools::PolygonCutToolsEnabled));
  tools->addRow(
    "",
    boolField(tr("Bezier bend tool"), Preferences::Tools::BezierBendToolEnabled));
  tools->addRow(
    "",
    boolField(tr("Symmetry tool"), Preferences::Tools::SymmetryToolEnabled));
  tools->addRow(
    "",
    boolField(
      tr("Rock and terrain generator tools"),
      Preferences::Tools::GeneratorToolsEnabled));
  tools->addRow(
    "",
    boolField(tr("Subdivision tool"), Preferences::Tools::SubdivisionToolEnabled));

  modes->addSection(tr("Face and edge modes"));
  modes->addRow(
    "", boolField(tr("Bevel mode"), Preferences::Tools::BevelModeEnabled));
  modes->addRow(
    "", boolField(tr("Inset mode"), Preferences::Tools::InsetModeEnabled));
  modes->addRow(
    "", boolField(tr("Spin mode"), Preferences::Tools::SpinModeEnabled));

  view->addSection(tr("View helpers"));
  view->addRow(
    "",
    boolField(
      tr("Preview Quake lighting"),
      Preferences::PreviewQuakeLighting));
  view->addRow(
    tr("Grid rotation (degrees)"),
    floatField(Preferences::GridRotation, 0.0, 90.0, 0, 15.0, "°"));
  view->addRow(
    "",
    boolField(
      tr("Use unified 3D brush grid"),
      Preferences::GridUseUnified3D));

  const auto columns = [&](QLayout* first, QLayout* second) {
    auto* layout = new QHBoxLayout{};
    layout->setSpacing(24);
    layout->addLayout(first, 1);
    layout->addLayout(second, 1);
    layout->setAlignment(first, Qt::AlignTop);
    layout->setAlignment(second, Qt::AlignTop);
    return layout;
  };
  auto* contentLayout = columns(master, tools);
  auto* row2 = columns(modes, view);
  auto* vertical = new QVBoxLayout{};
  vertical->setContentsMargins(0, 0, 0, 0);
  vertical->setSpacing(16);
  vertical->addLayout(contentLayout);
  vertical->addLayout(row2);

  auto* column = createPanelColumn(nullptr, PanelInsets::None);
  column->addLayout(vertical);
  column->addStretch();
  auto* content = new QWidget{};
  content->setLayout(column);

  auto* layout = new QVBoxLayout{this};
  layout->setContentsMargins(16, 8, 16, 0);
  layout->addWidget(createPanelScrollArea(content));
}

bool ReyondToolsPreferencePane::canResetToDefaults()
{
  return true;
}

void ReyondToolsPreferencePane::doResetToDefaults()
{
  for (const auto& binding : m_bindings)
  {
    binding.resetToDefault();
  }
}

void ReyondToolsPreferencePane::updateControls()
{
  for (const auto& binding : m_bindings)
  {
    binding.updateControl();
  }
}

bool ReyondToolsPreferencePane::validate()
{
  return true;
}

} // namespace tb::ui
