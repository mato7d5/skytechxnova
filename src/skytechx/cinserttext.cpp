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

#include "skcore.h"
#include "cinserttext.h"
#include "ui_cinserttext.h"
#include "cfontcolordlg.h"
#include "cskpainter.h"

static QFont lastFont;
static QString lastText = "";
static bool firstTime = true;

CInsertText::CInsertText(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CInsertText)
{
    ui->setupUi(this);

    if (firstTime)
    {
        lastFont.setFamily("Arial");
        lastFont.setPixelSize(18);
        firstTime = false;
    }

    m_font = lastFont;
    ui->lineEdit->setText(lastText);
    ui->lineEdit->selectAll();

    ui->radioButton->setChecked(true);
}

CInsertText::~CInsertText()
{
    delete ui;
}

/////////////////////////////////////////
void CInsertText::on_pushButton_clicked()
/////////////////////////////////////////
{
    CFontColorDlg dlg(this, &m_font);

    if (dlg.exec() == DL_OK)
    {
        m_font = dlg.m_font;
    }
}

///////////////////////////////////////////
void CInsertText::on_pushButton_3_clicked()
///////////////////////////////////////////
{
    m_text = ui->lineEdit->text();
    m_bRect = ui->checkBox->isChecked();

    if (ui->radioButton->isChecked())
        m_align = RT_TOP_LEFT;
    else
    if (ui->radioButton_2->isChecked())
        m_align = RT_BOTTOM_LEFT;
    else
    if (ui->radioButton_3->isChecked())
        m_align = RT_BOTTOM_RIGHT;
    else
    if (ui->radioButton_4->isChecked())
        m_align = RT_TOP_RIGHT;
    else
    if (ui->radioButton_5->isChecked())
        m_align = RT_CENTER;

    if (m_text.isEmpty())
    {
        ui->lineEdit->setFocus();
        return;
    }

    lastFont = m_font;
    lastText = m_text;

    done(DL_OK);
}

///////////////////////////////////////////
void CInsertText::on_pushButton_2_clicked()
///////////////////////////////////////////
{
    done(DL_CANCEL);
}
