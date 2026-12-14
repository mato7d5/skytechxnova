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

#ifndef __APPCONFIG_H__
#define __APPCONFIG_H__

#include <QString>
#include <QVariant>
#include <QMap>

class AppConfigName final {
public:
    static inline const QString AscomAlpacaRemoteServer {"ASCOM-ALPACA/RemoteServer"};
    static inline const QString AscomAlpacaRemoteServerPort {"ASCOM-ALPACA/RemoteServerPort"};
};

class AppConfig final {
private:
    AppConfig() = default;

public:
    static AppConfig& GetInstance();

    void SetValue(const QString& key, const QVariant& value);
    void SetValue(const QString& key, QVariant&& value);
    QVariant GetValue(const QString& key) const;

    void Save() const;
    void Load();

private:
    QMap<QString, QVariant> config_;
};

#endif // __APPCONFIG_H__
