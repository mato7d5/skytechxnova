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

#include "csellanguage.h"
#include "ui_csellanguage.h"
#include "skcore.h"

#include <QDir>

CSelLanguage::CSelLanguage(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CSelLanguage)
{
    ui->setupUi(this);

    QSettings settings;
    QString current = settings.value("language").toString();

    QDir dir("../languages/", "*.qm");
    dir.setFilter(QDir::Files);
    QFileInfoList list = dir.entryInfoList();

    for (int i = 0; i < list.count(); i++)
    {
        QListWidgetItem *item = new QListWidgetItem;
        QString str = list.at(i).baseName();

        str = str.toLower();
        str[0] = str[0].toUpper();

        item->setText(str);
        item->setData(Qt::UserRole, list.at(i).filePath());

        ui->listWidget->addItem(item);

        if (current == list.at(i).filePath())
        {
            ui->listWidget->setCurrentItem(item);
        }
    }
}

CSelLanguage::~CSelLanguage()
{
    delete ui;
}

void CSelLanguage::changeEvent(QEvent *e)
{
    QDialog::changeEvent(e);
    switch (e->type()) {
    case QEvent::LanguageChange:
        ui->retranslateUi(this);
        break;
    default:
        break;
    }
}

void CSelLanguage::on_pushButton_clicked()
{
    done(DL_CANCEL);
}

void CSelLanguage::on_pushButton_2_clicked()
{
    QList <QListWidgetItem *> item = ui->listWidget->selectedItems();

    if (item.count() == 0)
    {
        return;
    }

    QSettings settings;
    QString path = item[0]->data(Qt::UserRole).toString();

    if (settings.value("language").toString() == path)
    {
        done(DL_CANCEL);
        return;
    }

    settings.setValue("language", path);

    QMessageBox msg(tr("Information"),
                    tr("<b>Restart is required!</b><br><br>In order to change language it is need restart application!"),
                    QMessageBox::Question, QMessageBox::Yes, QMessageBox::Ok, QMessageBox::NoButton, this);

    msg.setButtonText(QMessageBox::Yes, tr("Restart"));
    if (msg.exec() == QMessageBox::Yes)
    {
        qDebug() << "restart";
        done(DL_OK);
        return;
    }

    done(DL_CANCEL);
}

void CSelLanguage::on_listWidget_doubleClicked(const QModelIndex &)
{
    on_pushButton_2_clicked();
}
