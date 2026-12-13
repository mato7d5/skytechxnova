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

#ifndef CCHARTDIALOG_H
#define CCHARTDIALOG_H

#include <QDialog>
#include <QtCharts/QChartView>

class QPrinter;

namespace Ui {
class CChartDialog;
}


class MyChartView : public QChartView
{
    Q_OBJECT
public:
    MyChartView(QChart *chart);

protected:
    void mouseMoveEvent(QMouseEvent *e);  

signals:
    void sigChartValue(const QDateTime &dt, double Y1, double Y2, bool isY2);
};

class CChartDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CChartDialog(QWidget *parent, const QString &object, QList<QPair<double, double> > &chart1, QList<QPair<double, double> > &chart2,
                          const QString &name1, const QString &name2, bool invertY1, bool invertY2);
    ~CChartDialog();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void slotPrintPreview(QPrinter *printer);

    void on_pushButton_4_clicked();

    void slotChartValue(const QDateTime &dt, double Y1, double Y2, bool isY2);

private:
    Ui::CChartDialog *ui;
    QChartView *m_chartView;
    bool m_invertY1;
    bool m_invertY2;
};

#endif // CCHARTDIALOG_H
