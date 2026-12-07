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

#include "cskeventdocdialog.h"
#include "ui_cskeventdocdialog.h"

#include "skcore.h"

#include <QPrinter>
#include <QPrintDialog>

AspectRatioPixmapLabel::AspectRatioPixmapLabel(QWidget *parent) :
    QFrame(parent)
{
}

void AspectRatioPixmapLabel::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    if (m_pix.isNull())
    {
        return;
    }
    QPixmap pix = m_pix.scaled(size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);

    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.drawPixmap(width() / 2 - pix.width() / 2, height() / 2 - pix.height() / 2, pix);
}

void AspectRatioPixmapLabel::setPixmap(const QPixmap &p)
{
    m_pix = p;
    update();
}

CSkEventDocDialog::CSkEventDocDialog(QWidget *parent, SkEventDocument *event) :
    QDialog(parent),
    ui(new Ui::CSkEventDocDialog)
{
    setWindowFlags(windowFlags() | Qt::WindowMaximizeButtonHint);
    m_event = event;

    const int screenHeight = QGuiApplication::primaryScreen()->geometry().height();

    ui->setupUi(this);
    resize(screenHeight * 0.8 / 1.414, screenHeight * 0.8);

    AspectRatioPixmapLabel *label = new AspectRatioPixmapLabel();
    m_label = label;
    ui->verticalLayout->addWidget(label);
    updateGeometry();

    QGraphicsDropShadowEffect *eff = new QGraphicsDropShadowEffect();
    eff->setBlurRadius(13);

    label->setGraphicsEffect(eff);
    label->setMinimumSize(512, 512);
    label->setFrameStyle(QFrame::Box);
}

CSkEventDocDialog::~CSkEventDocDialog()
{
    delete ui;
}

void CSkEventDocDialog::resizeEvent(QResizeEvent *)
{
    QImage image(getSize(), QImage::Format_ARGB32);
    m_event->create(&image, ui->checkBox->isChecked());

    QPixmap pixmap = QPixmap::fromImage(image);
    m_label->setPixmap(pixmap);
}

void CSkEventDocDialog::on_pushButton_clicked()
{
    done(DL_OK);
}

void CSkEventDocDialog::on_pushButton_2_clicked()
{
    QPrinter prn(QPrinter::ScreenResolution);
    QPrintDialog dlg(&prn, this);

    prn.setPageOrientation(QPageLayout::Portrait);
    prn.setPageMargins(QMarginsF(10, 10, 10, 10), QPageLayout::Millimeter);

    if (dlg.exec() == DL_CANCEL)
    {
        return;
    }

    m_event->create(&prn, ui->checkBox->isChecked());
}

void CSkEventDocDialog::on_checkBox_toggled(bool checked)
{
    QImage image(getSize(), QImage::Format_ARGB32);

    m_event->create(&image, checked);

    QPixmap pixmap = QPixmap::fromImage(image);
    m_label->setPixmap(pixmap);
}

QSize CSkEventDocDialog::getSize()
{
    int width = 800;
    return QSize(width, width * 1.414);
}

void CSkEventDocDialog::on_pushButton_3_clicked()
{
    QFileDialog dlg(this);

    QString file = dlg.getSaveFileName(this, tr("Save PDF File"), "", "PDF (*.pdf)");
    if (!file.isEmpty())
    {
        QPrinter printer(QPrinter::ScreenResolution);

        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setPageMargins(QMarginsF(5, 5, 5, 5), QPageLayout::Millimeter);
        printer.setPageSize(QPageSize(QPageSize::A4));
        printer.setOutputFileName(file);

        qDebug() << printer.paperRect(QPrinter::DevicePixel);

        m_event->create(&printer, ui->checkBox->isChecked());
    }
}
