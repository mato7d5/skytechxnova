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

#ifndef CSELTELEPLUG_H
#define CSELTELEPLUG_H

#include <QtGui>

#include "skcore.h"
#include "cteleplug.h"
#include "Alpaca/ASCOMAlpaca.h"
#include "Alpaca/AlpacaDevice.h"

#define TP_OBS_LOC_MODE_NONE           0
#define TP_OBS_LOC_MODE_TO             1
#define TP_OBS_LOC_MODE_FROM           2

extern int g_telePlugObsLocMode;

namespace Ui {
class CSelTelePlug;
}

class CSelTelePlug : public QDialog
{
    Q_OBJECT
  
public:
    explicit CSelTelePlug(QWidget *parent = 0);
    ~CSelTelePlug();

    QString m_libName;
  
protected:
    void changeEvent(QEvent *e);
  
private slots:
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();
    void on_listWidget_doubleClicked(const QModelIndex &index);
    void OnLoadedAlpacaServer(const QSharedPointer<AlpacaServer> server);

private:
    Ui::CSelTelePlug *ui_ {nullptr};
    QList<QSharedPointer<AlpacaDevice>> telescopes_ {};
    std::unique_ptr<ASCOMAlpaca> alpaca_ {};
};

#endif // CSELTELEPLUG_H
