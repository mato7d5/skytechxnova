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

#include "Alpaca/AlpacaTelescopeController.h"

AlpacaTelescopeController::AlpacaTelescopeController(const QUrl& device_url)
    : AlpacaController(device_url) 
{

}

void AlpacaTelescopeController::Setup() {
    QUrl url = BuildDeviceUrlForCommand("interfaceversion");
    if (url.isEmpty())
        return;

    connect(this, &AlpacaTelescopeController::SetupCompleted, this, &AlpacaTelescopeController::OnSetupCompleted);

    QNetworkRequest request(url);
    request.setTransferTimeout(5000);

    QNetworkReply* reply = network_manager_.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply] () {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            emit ErrorOccurred(reply->errorString());
            return;
        }

        QJsonParseError parse_error;
        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parse_error);
        
        if (parse_error.error != QJsonParseError::NoError) {
            emit ErrorOccurred(parse_error.errorString());
            return;
        }

        if (!doc.isObject()) {
            emit ErrorOccurred("Invalid JSON response");
            return;
        }

        int version = doc.object().value("Value").toInt();
        switch (version) {
            case 2:
                api_version_ = AlpacaAPIVersion::V2;
                break;
            case 3:
                api_version_ = AlpacaAPIVersion::V3;
                break;
            case 4:
                api_version_ = AlpacaAPIVersion::V4;
                break;
            default:
                api_version_ = AlpacaAPIVersion::Unknown;
                emit ErrorOccurred("Unsupported API version");
                break;
        }

        emit SetupCompleted();
    });
}

void AlpacaTelescopeController::Connect() {
    QUrl url = BuildDeviceUrlForCommand("connect");
    if (url.isEmpty())
        return;
    
    QNetworkRequest request(url);
    request.setTransferTimeout(5000);

    QNetworkReply* reply = network_manager_.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply] () {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            emit ErrorOccurred(reply->errorString());
            return;
        }

        QJsonParseError parse_error;
        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parse_error);
        
        if (parse_error.error != QJsonParseError::NoError) {
            emit ErrorOccurred(parse_error.errorString());
            return;
        }

        if (!doc.isObject()) {
            emit ErrorOccurred("Invalid JSON response");
            return;
        }

        int version = doc.object().value("Value").toInt();
    });
}

// slots
void AlpacaTelescopeController::OnSetupCompleted() {
    if (api_version_ == AlpacaAPIVersion::V4)
        Connect();
}
