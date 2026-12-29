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

#ifndef __ALPACA_CONTROLLER_H__
#define __ALPACA_CONTROLLER_H__

#include <QObject>
#include <QUrl>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QNetworkAccessManager>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

enum class AlpacaAPIVersion {
    Unknown,
    V2,
    V3,
    V4
};

class AlpacaController : public QObject {
    Q_OBJECT

public:
    explicit AlpacaController(const QUrl& device_url, int client_id) : QObject(), device_url_(device_url), client_id_(client_id) {}
    virtual ~AlpacaController() noexcept = default;

    AlpacaController(const AlpacaController&) = default;
    AlpacaController(AlpacaController&&) noexcept = default;
    AlpacaController& operator=(const AlpacaController&) = default;
    AlpacaController& operator=(AlpacaController&&) noexcept = default;

    virtual void Setup() = 0;

signals:
    void ErrorOccurred(const QString& error_message);
    void SetupCompleted();

protected:
    virtual QUrl BuildDeviceUrlForCommand(const QString& command) const;

    QNetworkAccessManager network_manager_;
    QUrl device_url_;
    unsigned int transaction_id_ { 1 };
    int client_id_ { 0 };
    AlpacaAPIVersion api_version_ { AlpacaAPIVersion::Unknown };
};

#endif // __ALPACA_CONTROLLER_H__
