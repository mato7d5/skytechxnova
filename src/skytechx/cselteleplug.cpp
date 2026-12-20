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
        ui_->radioButton_3->setChecked(true);
        break;

    case TP_OBS_LOC_MODE_TO:
        ui_->radioButton->setChecked(true);
        break;

    case TP_OBS_LOC_MODE_FROM:
        ui_->radioButton_2->setChecked(true);
        break;
    }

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
void CSelTelePlug::on_pushButton_clicked()
//////////////////////////////////////////
{
    QListWidgetItem *item = ui_->listWidget->currentItem();

    if (item == NULL)
        return;

    m_libName = item->data(Qt::UserRole).toString();

    if (ui_->radioButton_3->isChecked())
        g_telePlugObsLocMode = TP_OBS_LOC_MODE_NONE;
    else if (ui_->radioButton->isChecked())
        g_telePlugObsLocMode = TP_OBS_LOC_MODE_TO;
    if (ui_->radioButton_2->isChecked())
        g_telePlugObsLocMode = TP_OBS_LOC_MODE_FROM;

    QSettings set;

    set.setValue("tp_obs_loc_mode", g_telePlugObsLocMode);  

    done(DL_OK);
}

// on Cancel ///////////////////////////////
void CSelTelePlug::on_pushButton_2_clicked()
////////////////////////////////////////////
{
    m_libName = "";
    done(DL_CANCEL);
}

///////////////////////////////////////////////////////////////////
void CSelTelePlug::on_listWidget_doubleClicked(const QModelIndex &)
///////////////////////////////////////////////////////////////////
{
    on_pushButton_clicked();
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

        ui_->listWidget->addItem(item);
    }

     telescopes_.append(telescopes);
}
