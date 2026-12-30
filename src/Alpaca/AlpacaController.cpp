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

#include "Alpaca/AlpacaController.h"

#include <QUrlQuery>
#include <QTimer>

AlpacaController::AlpacaController(const QUrl& device_url, int client_id)
    : QObject(), device_url_(device_url), client_id_(client_id)
{
    connect(this, &AlpacaController::ConnectionInProgress, this, &AlpacaController::OnConnectionInProgress);
    connect(this, &AlpacaController::DisconnectionInProgress, this, &AlpacaController::OnDisconnectionInProgress);
}

QUrl AlpacaController::BuildDeviceUrlForCommand(const QString& command) const {
    if (device_url_.isEmpty())
        return QUrl();

    QUrl url(device_url_.toString() + "/" + command);
    url.setPort(device_url_.port());

    return url;
}

void AlpacaController::Connect() {
    ChangeConnetionStatus(true);
}

void AlpacaController::Disconnect() {
    ChangeConnetionStatus(false);
}

void AlpacaController::OnConnectionInProgress(int client_id, unsigned int transaction_id) {
    connecting_timer_.setRemainingTime(5000);
    PollConneting(true);
}

void AlpacaController::OnDisconnectionInProgress(int client_id, unsigned int transaction_id) {
    connecting_timer_.setRemainingTime(5000);
    PollConneting(false);
}

void AlpacaController::PollConneting(bool connected) {
    if (connecting_timer_.hasExpired()) {
        emit ErrorOccurred("Connection timed out");
        return;
    }

    QUrl url = BuildDeviceUrlForCommand("connected");
    if (url.isEmpty()) {
        emit ErrorOccurred("Invalid device URL");
        return;
    }

    QUrlQuery params;
    params.addQueryItem("ClientID", QString::number(client_id_));
    params.addQueryItem("ClientTransactionID", QString::number(transaction_id_++));

    url.setQuery(params.query(QUrl::FullyEncoded).toUtf8());

    QNetworkRequest request(url);
    request.setTransferTimeout(5000);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");

    QNetworkReply* reply = network_manager_.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, connected] () {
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

        int error_code = doc.object().value("ErrorNumber").toInt();
        if (error_code != 0) {
            emit ErrorOccurred(doc.object().value("ErrorMessage").toString());
            return;
        }

        bool status = doc.object().value("Value").toBool();
       
        if (connected) {
            this->connected_ = status;

            if (status)
                emit Connected();

            return;
        } 
        else {
            this->connected_ = status;

            if (!status)
                emit Disconnected();
            
            return;
        }
    });

    QTimer::singleShot(200, this, [this, connected] () { PollConneting(connected); });
}

void AlpacaController::ChangeConnetionStatus(bool status) {
    QUrl url = BuildDeviceUrlForCommand("connected");
    if (url.isEmpty())
        return;
    
    QNetworkRequest request(url);
    request.setTransferTimeout(5000);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");

    QUrlQuery params;
    params.addQueryItem("ClientID", QString::number(client_id_));
    params.addQueryItem("ClientTransactionID", QString::number(transaction_id_++));
    params.addQueryItem("Connected", status ? "True" : "False");

    QNetworkReply* reply = network_manager_.put(request, params.query(QUrl::FullyEncoded).toUtf8());
    connect(reply, &QNetworkReply::finished, this, [this, reply, status] () {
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

        int error_code = doc.object().value("ErrorNumber").toInt();
        if (error_code != 0) {
            emit ErrorOccurred(doc.object().value("ErrorMessage").toString());
            return;
        }

        if (status) {
            emit ConnectionInProgress(client_id_, transaction_id_++);
        } else {
            emit DisconnectionInProgress(client_id_, transaction_id_++);
        }
    });
}

void AlpacaController::ExecutePropertyQuery(AlpacaControllerProperty property) {
    QString property_str;

    switch (property) {
        case AlpacaControllerProperty::CanSlew:
            property_str = "canslew";
            break;
        case AlpacaControllerProperty::Connected:
            property_str = "connected";
            break;
        default:
            emit ErrorOccurred("Unsupported property");
            return;
    }
    
    QUrl url = BuildDeviceUrlForCommand(property_str);
    if (url.isEmpty())
        return;

    QNetworkRequest request(url);
    request.setTransferTimeout(5000);

    QUrlQuery params;
    params.addQueryItem("ClientID", QString::number(client_id_));
    params.addQueryItem("ClientTransactionID", QString::number(transaction_id_++));

    QNetworkReply* reply = network_manager_.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, property] () {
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

        int error_code = doc.object().value("ErrorNumber").toInt();
        if (error_code != 0) {
            emit ErrorOccurred(doc.object().value("ErrorMessage").toString());
            return;
        }

        bool value = doc.object().value("Value").toBool();

        emit AlpacaPropertyQueryCompleted(property, value);
    });
}
