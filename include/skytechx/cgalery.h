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

#ifndef CGALERY_H
#define CGALERY_H

#include <QtGui>
#include <QtWidgets>

#include "cskpainter.h"
#include "cdb.h"

typedef struct
{
    QPixmap   pix;
    QString   path;
    QString   name;
    bool      found;
} pixmap_t;

Q_DECLARE_METATYPE(pixmap_t)

class CGalleryArea : public QAbstractScrollArea
{
    Q_OBJECT

public:
    CGalleryArea(QWidget *parent = nullptr);

protected slots:
    void slotLoad(const QPixmap &pix, const QString &name, const QString &path, bool found);
    void slotDoubleClicked(QModelIndex);
    void slotDeleteItem();

private:
    QListWidget *m_list;
    QVBoxLayout *m_layout;
};


class CGalLoader : public QThread
{
    Q_OBJECT

public:
    void run(void);

    QString m_id;

signals:
    void sigLoad(const QPixmap &pix, const QString &name, const QString &path, bool found);
};

namespace Ui {
class CGalery;
}

class CGalery : public QDialog
{
    Q_OBJECT

public:
    explicit CGalery(QWidget *parent, const QString &id, const QString &name);
    ~CGalery();

protected:
    void changeEvent(QEvent *e);

    CGalleryArea     *m_area;
    CGalLoader        m_load;
    QString           m_id;
    QString           m_name;

private:
    Ui::CGalery *ui;

signals:
    void sigLoad(const QPixmap &pix, const QString &name, const QString &path, bool found);
    void sigDelete();

private slots:

    void on_pushButton_2_clicked();
    void on_pushButton_clicked();
    void on_pushButton_3_clicked();
};

#endif // CGALERY_H
