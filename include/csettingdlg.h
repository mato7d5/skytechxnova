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

#ifndef CSETTINGDLG_H
#define CSETTINGDLG_H

#include <QtCore>
#include <QtGui>

#include "skcore.h"
#include "setting.h"

namespace Ui {
class CSettingDlg;
}

class CSettingDlg : public QDialog
{
    Q_OBJECT
  
public:
    explicit CSettingDlg(QWidget *parent = 0);
    ~CSettingDlg();
  
protected:
    void changeEvent(QEvent *e);

    void makeBkGrad();
    void setFrameStyle(QFrame *frm, int font);

    QPixmap *m_bkGradient;
  
private slots:
    void on_pushButton_21_clicked();

    void on_pushButton_23_clicked();

    void on_pushButton_22_clicked();

    void on_checkBox_3_toggled(bool checked);

    void on_checkBox_4_toggled(bool checked);

    void on_pushButton_20_clicked();

private:
    Ui::CSettingDlg *ui;
};

#endif // CSETTINGDLG_H
