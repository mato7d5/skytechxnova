/***********************************************************************
This file is part of SkytechX Nova, a fork of SkytechX.

Original author (SkytechX):
  Copyright (C) 2013-2018 Pavel Mráz
  <http://www.skytechx.eu>, <https://github.com/PavelMr/skytechx>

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

#include "cselteleplug.h"
#include "ui_cselteleplug.h"
#include "Global.h"
#include "Alpaca/AlpacaController.h"

#include <algorithm>

/////////////////////////////////////////////
CSelTelePlug::CSelTelePlug(QWidget *parent) :
    QDialog(parent),
    ui_(new Ui::CSelTelePlug)
/////////////////////////////////////////////
{
    ui_->setupUi(this);

    QSettings set;
    auto app_telescope = GetApplicationTelescope();

    alpaca_ = std::make_unique<ASCOMAlpaca>(this);
    connect(alpaca_.get(), &ASCOMAlpaca::AlpacaServerLoaded, this, &CSelTelePlug::OnLoadedAlpacaServer);
    connect(alpaca_.get(), &ASCOMAlpaca::Timeout, this, &CSelTelePlug::OnAlpacaTimeout);
    
    alpaca_->StartDiscovery(5000);

    ui_->statusLabel->setStyleSheet("color: green;");
    ui_->statusLabel->setText(tr("Discovering Alpaca servers..."));

    app_telescope->tele_observer_location_mode_ = set.value("tp_obs_loc_mode", TP_OBS_LOC_MODE_NONE).toInt();

    switch (app_telescope->tele_observer_location_mode_) {
    case TP_OBS_LOC_MODE_NONE:
        ui_->observerOptionNoneRadioButton->setChecked(true);
        break;

    case TP_OBS_LOC_MODE_TO:
        ui_->observerLocationToTelescopeRadioButton->setChecked(true);
        break;

    case TP_OBS_LOC_MODE_FROM:
        ui_->observerLocationFromTelescopeRadioButton->setChecked(true);
        break;
    }

    ui_->okBtn->setEnabled(false);

    connect(ui_->okBtn, &QPushButton::clicked, this, &CSelTelePlug::onOk);
    connect(ui_->cancelBtn, &QPushButton::clicked, this, &CSelTelePlug::onCancel);
}

/////////////////////////////
CSelTelePlug::~CSelTelePlug()
/////////////////////////////
{
    delete ui_;
}

/////////////////////////////////////////
void CSelTelePlug::changeEvent(QEvent *e)
/////////////////////////////////////////
{
    QDialog::changeEvent(e);
    switch (e->type()) {
    case QEvent::LanguageChange:
        ui_->retranslateUi(this);
        break;
    default:
        break;
    }
}

// on OK /////////////////////////////////
void CSelTelePlug::onOk()
//////////////////////////////////////////
{
    QListWidgetItem *item = ui_->telescopeList->currentItem();

    if (item == nullptr)
        return;

    auto telescope_id = item->data(Qt::UserRole).toString();
    auto telescope = std::find_if(telescopes_.cbegin(), telescopes_.cend(), [&telescope_id] (const auto& t) {
        if (t->DeviceUniqueId() == telescope_id)
            return true;

        return false;
    });

    if (telescope == telescopes_.cend())
        return;

    auto app_telescope = GetApplicationTelescope();
    app_telescope->device_ = *telescope;
    
    auto controller = app_telescope->device_->Controller();
    
    connect(controller.get(), &AlpacaController::Connected, this, &CSelTelePlug::OnTelescopeConnected);
    controller->Setup();

    if (ui_->observerOptionNoneRadioButton->isChecked())
        app_telescope->tele_observer_location_mode_ = TP_OBS_LOC_MODE_NONE;
    else if (ui_->observerLocationToTelescopeRadioButton->isChecked())
        app_telescope->tele_observer_location_mode_ = TP_OBS_LOC_MODE_TO;
    if (ui_->observerLocationFromTelescopeRadioButton->isChecked())
        app_telescope->tele_observer_location_mode_ = TP_OBS_LOC_MODE_FROM;

    QSettings set;
    set.setValue("tp_obs_loc_mode", app_telescope->tele_observer_location_mode_);  

    ui_->statusLabel->setStyleSheet("color: green;");
    ui_->statusLabel->setText(tr("Telescope is connecting."));
}

// on Cancel ///////////////////////////////
void CSelTelePlug::onCancel()
////////////////////////////////////////////
{
    QDialog::reject();
}

///////////////////////////////////////////////////////////////////
void CSelTelePlug::onTelescopeListsDoubleClicked(const QModelIndex& index)
///////////////////////////////////////////////////////////////////
{
    ui_->okBtn->setEnabled(true);
    onOk();
}

void CSelTelePlug::OnLoadedAlpacaServer(const QSharedPointer<AlpacaServer> server) {
    if (server == nullptr)
        return;

    auto telescopes = server->GetDevices(AlpacaDeviceType::Telescope);

    for (const auto &telescope : telescopes) {
        QListWidgetItem *item = new QListWidgetItem(telescope->GetDeviceAsString());
        item->setData(Qt::UserRole, telescope->DeviceUniqueId());

        ui_->telescopeList->addItem(item);
    }

    if (ui_->telescopeList->count() > 0) {
        ui_->telescopeList->setCurrentRow(0);
        ui_->okBtn->setEnabled(true);
    }

    telescopes_.append(telescopes);
}

void CSelTelePlug::OnAlpacaTimeout() {
    ui_->statusLabel->setStyleSheet("color: black;");
    ui_->statusLabel->clear();
}

void CSelTelePlug::OnTelescopeConnected() {
    ui_->statusLabel->setStyleSheet("color: green;");
    ui_->statusLabel->setText(tr("Telescope connected."));

    QDialog::accept();
}
