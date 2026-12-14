/***********************************************************************
This file is part of SkytechX Nova.

Author of SkytechX Nova:
  Copyright (C) 2026 Martin Mančuška <martin@martin-in.space>
  and SkytechX Nova contributors

SkytechX Nova is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SkytechX Nova is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with SkytechX Nova.  If not, see <https://www.gnu.org/licenses/>.

SPDX-License-Identifier: GPL-3.0-or-later
License text: COPYING (in the source tree),
              <https://www.gnu.org/licenses/gpl-3.0.html>
************************************************************************/

#include "AppConfig.h"

#include <QSettings>

AppConfig& AppConfig::GetInstance() {
    static AppConfig instance;
    return instance;
}

void AppConfig::SetValue(const QString& key, const QVariant& value) {
    config_[key] = value;
}

void AppConfig::SetValue(const QString& key, QVariant&& value) {
    config_[key] = std::move(value);
}

QVariant AppConfig::GetValue(const QString& key) const {
    return config_.value(key);
}

void AppConfig::Save() const {
    if (!config_.isEmpty()) {
        QSettings settings;

        for (const auto [key, value]: config_.asKeyValueRange()) {
            settings.setValue(key, value);
        }
    }
}

void AppConfig::Load() {
    QSettings settings;

    for (const QString& key : settings.allKeys()) {
        config_[key] = settings.value(key);
    }
}
