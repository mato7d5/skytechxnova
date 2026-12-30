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
#include <QDeadlineTimer>
#include <QDebug>

enum class AlpacaAPIVersion {
    Unknown,
    V2,
    V3,
    V4
};

enum class AlpacaControllerProperty {
    CanSlew,
    Connected
};

class AlpacaController : public QObject {
    Q_OBJECT

public:
    explicit AlpacaController(const QUrl& device_url, int client_id);

    AlpacaController(const AlpacaController&) = default;
    AlpacaController(AlpacaController&&) noexcept = default;
    AlpacaController& operator=(const AlpacaController&) = default;
    AlpacaController& operator=(AlpacaController&&) noexcept = default;

    virtual void Setup() = 0;
    virtual void Connect();
    virtual void Disconnect();

    virtual void ExecutePropertyQuery(AlpacaControllerProperty property);

    virtual bool IsConnected() const noexcept final { return connected_; }

signals:
    void ErrorOccurred(const QString& error_message);
    void SetupCompleted();
    void ConnectionInProgress(int client_id, unsigned int transaction_id);
    void DisconnectionInProgress(int client_id, unsigned int transaction_id);
    void Connected();
    void Disconnected();
    void AlpacaPropertyQueryCompleted(AlpacaControllerProperty property, bool value);

public slots:
    void OnConnectionInProgress(int client_id, unsigned int transaction_id);
    void OnDisconnectionInProgress(int client_id, unsigned int transaction_id);

protected:
    virtual QUrl BuildDeviceUrlForCommand(const QString& command) const;

    QNetworkAccessManager network_manager_;
    QUrl device_url_;
    QDeadlineTimer connecting_timer_;
    unsigned int transaction_id_ { 1 };
    int client_id_ { 0 };
    AlpacaAPIVersion api_version_ { AlpacaAPIVersion::Unknown };
    bool connected_ { false };

private:
    void ChangeConnetionStatus(bool connect);
    void PollConneting(bool connected);
};

#endif // __ALPACA_CONTROLLER_H__
