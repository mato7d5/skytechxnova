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

#include <QtCore>
#include "skcore.h"
#include "cstylesel.h"
#include "ui_cstylesel.h"

extern QApplication *g_pApp;

void loadQSSStyle(const QString &fileName)
{
    QString path;
    QSettings set;

    if (fileName.isEmpty())
    {
        path = set.value("qss_style", "./data/styles/normal.qss").toString();
    }
    else
    {
        path = fileName;
    }

    QString str = readAllFile(path).replace("url(","url(" + QString("./data/styles/"));
    g_pApp->setStyleSheet(str);
}


CStyleSel::CStyleSel(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CStyleSel)
{
    ui->setupUi(this);

    QDir dir("./data/styles/", "*.qss");
    dir.setFilter(QDir::Files);
    QFileInfoList list = dir.entryInfoList();

    for (int i = 0; i < list.count(); i++)
    {
        QListWidgetItem *item = new QListWidgetItem;
        QString str = list.at(i).fileName();

        str = str.toLower();
        str[0] = str[0].toUpper();

        item->setText(str);
        item->setData(Qt::UserRole, list.at(i).filePath());
        ui->listWidget->addItem(item);
    }
}

///////////////////////
CStyleSel::~CStyleSel()
///////////////////////
{
    delete ui;
}

// on OK ////////////////////////////////
void CStyleSel::on_pushButton_2_clicked()
/////////////////////////////////////////
{
    QList <QListWidgetItem *> item = ui->listWidget->selectedItems();

    if (item.count() == 0)
        return;

    QString path = item[0]->data(Qt::UserRole).toString();
    qDebug("%s", qPrintable(path));
    QSettings set;

    set.setValue("qss_style", path);

    loadQSSStyle();

    done(DL_OK);
}

///////////////////////////////////////
void CStyleSel::on_pushButton_clicked()
///////////////////////////////////////
{
    loadQSSStyle();
    done(DL_CANCEL);
}

////////////////////////////////////////////////////////////////
void CStyleSel::on_listWidget_doubleClicked(const QModelIndex &)
////////////////////////////////////////////////////////////////
{
    on_pushButton_2_clicked();
}


void CStyleSel::on_pushButton_3_clicked()
{
    QList <QListWidgetItem *> item = ui->listWidget->selectedItems();

    if (item.count() == 0)
        return;

    QString path = item[0]->data(Qt::UserRole).toString();
    loadQSSStyle(path);
}
