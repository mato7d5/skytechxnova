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

#ifndef CSOHOIMG_H
#define CSOHOIMG_H

#include <QDialog>
#include "cimageview.h"
#include "curlfile.h"

#include <QNetworkRequest>
#include <QNetworkReply>
#include <QNetworkAccessManager>


namespace Ui {
class CSohoImg;
}

class CSohoImg : public QDialog
{
    Q_OBJECT

public:
    explicit CSohoImg(QWidget *parent = 0);
    ~CSohoImg();

protected:
    void changeEvent(QEvent *e);
    void resizeEvent(QResizeEvent *e);
    void keyPressEvent(QKeyEvent *e);

    QList <urlItem_t>      tListUrl;
    QNetworkAccessManager *manager;
    uint                   m_hash;

private slots:
    void on_pushButton_2_clicked();
    void slotDownFinished(QNetworkReply *reply);

    void on_comboBox_currentIndexChanged(int index);

    void on_pushButton_clicked();

private:
    Ui::CSohoImg *ui;
};

#endif // CSOHOIMG_H
