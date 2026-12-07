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

#ifndef COBJINFO_H
#define COBJINFO_H

#include <QtCore>
#include <QtGui>
#include <QtNetwork>
#include <QResizeEvent>

#include "cobjfillinfo.h"
#include "cmapview.h"
#include "cpixmapwidget.h"
#include "cxmlsimplemapparser.h"

namespace Ui {
class CObjInfo;
}

class CObjInfo : public QDialog
{
    Q_OBJECT

public:
    explicit CObjInfo(QWidget *parent = 0);
    ~CObjInfo();
    void init(CMapView *map, const mapView_t *view, const mapObj_t *obj);

    ofiItem_t              m_infoItem;

protected:
    void changeEvent(QEvent *e);
    void fillInfo(const mapView_t *view, ofiItem_t *info);
    QString getSpaces(int len, int maxLen);
    QPixmap getPlanetPixmap(int w, int h);
    void resizeEvent(QResizeEvent *);
    QString addPhysicalInfo(CXMLSimpleMapParser *parser, const QString& mapIndex, const QString& label);

    CMapView              *m_map;
    CPixmapWidget         *m_pixmapWidget;

private:
    Ui::CObjInfo *ui;

public slots:

private slots:
    void on_clb_ok_clicked();
    void on_clb_center_clicked();
    void on_clb_center_zoom_clicked();
    void on_pushButton_clicked();
    void on_clb_slew_clicked();
    void on_clb_gallery_clicked();
    void on_clb_tracking_clicked();
    void on_clb_sync_clicked();
    void on_cb_print_clicked();
    void on_cb_simbad_clicked();
    void on_cb_copy1_clicked();
    void on_cb_copy2_clicked();
    void on_tabWidget_currentChanged(int index);
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();
};

#endif // COBJINFO_H
