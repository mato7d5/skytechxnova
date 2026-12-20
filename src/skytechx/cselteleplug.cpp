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

int g_telePlugObsLocMode;

/////////////////////////////////////////////
CSelTelePlug::CSelTelePlug(QWidget *parent) :
    QDialog(parent),
    ui_(new Ui::CSelTelePlug)
/////////////////////////////////////////////
{
    ui_->setupUi(this);

    QSettings set;

    alpaca_ = std::make_unique<ASCOMAlpaca>(this);
    connect(alpaca_.get(), &ASCOMAlpaca::AlpacaServerLoaded, this, &CSelTelePlug::OnLoadedAlpacaServer);
    alpaca_->StartDiscovery(5000);

    g_telePlugObsLocMode = set.value("tp_obs_loc_mode", TP_OBS_LOC_MODE_NONE).toInt();

    switch (g_telePlugObsLocMode)
    {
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

   /* QDir dir("./data/plugins/telescope/", "*.dll");
    dir.setFilter(QDir::Files);
    QFileInfoList list = dir.entryInfoList();

    for (int i = 0; i < list.count(); i++)
    {
        QFileInfo fi = list.at(i);
        QString name = tpGetDriverName(fi.filePath());

        if (!name.isEmpty())
        {
            QListWidgetItem *item = new QListWidgetItem(name);
            item->setData(Qt::UserRole, fi.filePath());
            ui->listWidget->addItem(item);
        }
    }
    if (ui->listWidget->count() > 0)
        ui->listWidget->setCurrentRow(0);*/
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

    if (item == NULL)
        return;

   // m_libName = item->data(Qt::UserRole).toString();

    if (ui_->observerOptionNoneRadioButton->isChecked())
        g_telePlugObsLocMode = TP_OBS_LOC_MODE_NONE;
    else if (ui_->observerLocationToTelescopeRadioButton->isChecked())
        g_telePlugObsLocMode = TP_OBS_LOC_MODE_TO;
    if (ui_->observerLocationFromTelescopeRadioButton->isChecked())
        g_telePlugObsLocMode = TP_OBS_LOC_MODE_FROM;

    QSettings set;

    set.setValue("tp_obs_loc_mode", g_telePlugObsLocMode);  

    QDialog::accept();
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

    telescopes_.clear();

    /*for (int i = 0; i < list.count(); i++)
    {
        QFileInfo fi = list.at(i);
        QString name = tpGetDriverName(fi.filePath());

        if (!name.isEmpty())
        {
            QListWidgetItem *item = new QListWidgetItem(name);
            item->setData(Qt::UserRole, fi.filePath());
            ui->listWidget->addItem(item);
        }
    }
    if (ui->listWidget->count() > 0)
        ui->listWidget->setCurrentRow(0);*/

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
