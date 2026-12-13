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

#include "chorizoneditor.h"
#include "ui_chorizoneditor.h"

#include <QFileDialog>

CHorizonEditor::CHorizonEditor(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CHorizonEditor)
{
    ui->setupUi(this);
    ui->frame->setEditor(ui->plainTextEdit);
    ui->frame->setCurrentText(ui->lineEdit->text());
}

CHorizonEditor::~CHorizonEditor()
{
    delete ui;
}

void CHorizonEditor::on_lineEdit_textChanged(const QString &arg1)
{
    ui->frame->setCurrentText(arg1);
}

void CHorizonEditor::on_pushButton_clicked()
{
    QString name = QFileDialog::getOpenFileName(this, tr("Open a File"),
        QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/horizons", "Horizon file (*.hrz)");

    if (!name.isEmpty())
    {
        ui->frame->load(name);
    }
}

void CHorizonEditor::on_tabWidget_currentChanged(int index)
{
    if (index == 0)
    {
        QTemporaryFile name(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/horizons" + "/XXXXXX");

        if (name.open())
        {
            QFile f(name.fileName());
            QTextStream ts(&f);

            qDebug() << name.fileName();

            if (f.open(QFile::WriteOnly | QFile::Text))
            {
                ts << ui->plainTextEdit->toPlainText();
                f.close();
            }
            if (!ui->frame->load(name.fileName()))
            {
                ui->tabWidget->setCurrentIndex(1);
                msgBoxError(this, tr("Error in parsing file!"));
            }
            f.remove();
        }
    }
}

void CHorizonEditor::on_pushButton_5_clicked()
{
    ui->frame->removeTexture();
}

void CHorizonEditor::on_pushButton_4_clicked()
{
    QString name = QFileDialog::getOpenFileName(this, tr("Open a File"),
        QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/horizons", "PNG File (*.png)");

    if (!name.isEmpty())
    {
        ui->frame->setTexture(name);
    }
}

void CHorizonEditor::on_pushButton_2_clicked()
{
    QString name = QFileDialog::getSaveFileName(this, tr("Save a File"),
        QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/horizons", "Horizon file (*.hrz)");

    if (!name.isEmpty())
    {
        QFile f(name);
        QTextStream ts(&f);

        if (f.open(QFile::WriteOnly | QFile::Text))
        {
            ts << ui->plainTextEdit->toPlainText();
            f.close();
        }
    }
}

void CHorizonEditor::on_pushButton_3_clicked()
{
    if (msgBoxQuest(this, tr("Do you wish save to file?")))
    {
        on_pushButton_2_clicked();
    }

    done(DL_OK);
}
