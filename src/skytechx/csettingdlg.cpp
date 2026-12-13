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

#include "csettingdlg.h"
#include "ui_csettingdlg.h"

/*
#include "qtpropertymanager.h"
#include "qtvariantproperty.h"
#include "qttreepropertybrowser.h"
*/

CSettingDlg::CSettingDlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CSettingDlg)
{
    ui->setupUi(this);

    m_bkGradient = new QPixmap(ui->label_10->width(), ui->label_10->height());
    makeBkGrad();

    ui->checkBox_3->setChecked(g_skSet.map.background.bStatic);
    ui->checkBox_4->setChecked(!g_skSet.map.background.bStatic);

    ui->frame_16->setStyleSheet("background : " + QColor(g_skSet.map.background.staticColor).name());

    ui->frame->setValues(g_skSet.map.starRange, 10);
    ui->spinBox->setValue(R2D(g_skSet.map.star.propNamesFromFov));
    ui->spinBox_3->setValue(R2D(g_skSet.map.star.bayerFromFov));
    ui->spinBox_4->setValue(R2D(g_skSet.map.star.flamsFromFov));

    ui->checkBox->setChecked(g_skSet.map.star.bayerPriority);

    setFrameStyle(ui->frame_12, FONT_STAR_PNAME);

    ////////////////////


}

CSettingDlg::~CSettingDlg()
{
    delete m_bkGradient;
    delete ui;
}

void CSettingDlg::changeEvent(QEvent *e)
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

//////////////////////////////
void CSettingDlg::makeBkGrad()
//////////////////////////////
{
    QPainter p;
    QLinearGradient g(QPoint(0, 0), QPoint(m_bkGradient->width() - 1, m_bkGradient->height()));

    g.setColorAt(0, g_skSet.map.background.dynamicColor[0]);
    g.setColorAt(0.5f, g_skSet.map.background.dynamicColor[1]);
    g.setColorAt(1, g_skSet.map.background.dynamicColor[2]);

    p.begin(m_bkGradient);
    p.fillRect(m_bkGradient->rect(), g);
    p.end();

    ui->label_10->setPixmap(*m_bkGradient);
}

//////////////////////////////////////////////////////
void CSettingDlg::setFrameStyle(QFrame *frm, int font)
//////////////////////////////////////////////////////
{
    frm->setStyleSheet("background : " + QColor(g_skSet.fonst[font].color).name());
}

// nigth color /////////////////////////////
void CSettingDlg::on_pushButton_21_clicked()
////////////////////////////////////////////
{
    QColorDialog dlg(this);

    dlg.setCurrentColor(g_skSet.map.background.dynamicColor[0]);

    if (dlg.exec() == DL_OK)
    {
        g_skSet.map.background.dynamicColor[0] = dlg.selectedColor().toRgb().rgba();
        makeBkGrad();
    }
}

// twilight color /////////////////////////
void CSettingDlg::on_pushButton_23_clicked()
////////////////////////////////////////////
{
    QColorDialog dlg(this);

    dlg.setCurrentColor(g_skSet.map.background.dynamicColor[1]);

    if (dlg.exec() == DL_OK)
    {
        g_skSet.map.background.dynamicColor[1] = dlg.selectedColor().toRgb().rgba();
        makeBkGrad();
    }
}

// day color ///////////////////////////////
void CSettingDlg::on_pushButton_22_clicked()
////////////////////////////////////////////
{
    QColorDialog dlg(this);

    dlg.setCurrentColor(g_skSet.map.background.dynamicColor[2]);

    if (dlg.exec() == DL_OK)
    {
        g_skSet.map.background.dynamicColor[2] = dlg.selectedColor().toRgb().rgba();
        makeBkGrad();
    }
}

/////////////////////////////////////////////////////
void CSettingDlg::on_checkBox_3_toggled(bool checked)
/////////////////////////////////////////////////////
{
    g_skSet.map.background.bStatic = checked;
    ui->checkBox_4->setChecked(!g_skSet.map.background.bStatic);
}

/////////////////////////////////////////////////////
void CSettingDlg::on_checkBox_4_toggled(bool checked)
/////////////////////////////////////////////////////
{
    g_skSet.map.background.bStatic = !checked;
    ui->checkBox_3->setChecked(g_skSet.map.background.bStatic);
}

////////////////////////////////////////////
void CSettingDlg::on_pushButton_20_clicked()
////////////////////////////////////////////
{
    QColorDialog dlg(this);

    dlg.setCurrentColor(g_skSet.map.background.staticColor);

    if (dlg.exec() == DL_OK)
    {
        g_skSet.map.background.staticColor = dlg.selectedColor().toRgb().rgba();
        ui->frame_16->setStyleSheet("background : " + QColor(g_skSet.map.background.staticColor).name());
    }
}
