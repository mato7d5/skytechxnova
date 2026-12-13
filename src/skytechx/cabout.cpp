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

#include "cabout.h"
#include "ui_cabout.h"
#include "skcore.h"
#include "cdso.h"
#include "Gsc.h"
#include "Usno2A.h"
#include "build.h"

#include <QtCore>

CAbout::CAbout(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CAbout)
{
    QPropertyAnimation *animation = new QPropertyAnimation(this, "windowOpacity");
    animation->setDuration(1000);
    animation->setStartValue(0);
    animation->setEndValue(1);
    animation->start();

    ui->setupUi(this);
    setFixedWidth(width());

    // header image with authors (one per line)
    {
        QPixmap logo(":/res/skytech_about.png");
        QPainter p(&logo);

        const QStringList authors =
        {
            QString::fromUtf8("© " SK_ORIGINAL_YEARS " " SK_ORIGINAL_AUTHOR).replace('-', QChar(0x2013)),
            QString::fromUtf8("© 2026 " SK_AUTHOR),
        };

        QFont font = p.font();
        font.setPixelSize(11);
        p.setFont(font);
        p.setPen(QColor(125, 139, 174));
        p.setRenderHint(QPainter::TextAntialiasing, true);

        const int lineHeight = 13;
        QRect rc(35, 101 - lineHeight * authors.count(), logo.width() - 35, lineHeight);

        for (const QString &author : authors)
        {
            p.drawText(rc, Qt::AlignLeft | Qt::AlignVCenter, author);
            rc.translate(0, lineHeight);
        }

        p.end();
        ui->label->setPixmap(logo);
    }

    QString winVer;

#if defined(_MSC_VER)
    winVer = QString(" MSVC %1").arg(_MSC_VER);
#elif defined(__clang__)
    winVer = " Clang";
#else
    winVer = " G++";
#endif

    winVer += " " + QSysInfo::buildAbi();

    QString homepage;
    if (!QString(SK_HOMEPAGE).isEmpty())
    {
        homepage = QString("Homepage : <a href=\"%1\">%1</a><br>").arg(SK_HOMEPAGE);
    }

    ui->textBrowser_about->setOpenExternalLinks(true);
    ui->textBrowser_about->setHtml(QString("<html><body><b>" SK_APP_NAME "</b><br>"
                                           "Version %1<br><br>"
                                           SK_COPYRIGHT "<br>"
                                           "Author : " SK_AUTHOR " &lt;<a href=\"mailto:" SK_AUTHOR_EMAIL "\">" SK_AUTHOR_EMAIL "</a>&gt;<br>"
                                           "%7"
                                           "<br>"
                                           "SkytechX Nova is a continuation (fork) of the no longer maintained "
                                           "<b>" SK_ORIGINAL_NAME "</b> program.<br>"
                                           SK_ORIGINAL_NAME " Copyright (C) " SK_ORIGINAL_YEARS ", " SK_ORIGINAL_AUTHOR "<br>"
                                           "Original homepage : <a href=\"" SK_ORIGINAL_WEB "\">" SK_ORIGINAL_WEB "</a><br>"
                                           "Original source code : <a href=\"" SK_ORIGINAL_SOURCE "\">" SK_ORIGINAL_SOURCE "</a><br>"
                                           "<br>"
                                           "This program is free software: you can redistribute it and/or modify it "
                                           "under the terms of the GNU General Public License as published by "
                                           "the Free Software Foundation, either version 3 of the License, or "
                                           "(at your option) any later version.<br>"
                                           "This program is distributed in the hope that it will be useful, "
                                           "but WITHOUT ANY WARRANTY; without even the implied warranty of "
                                           "MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. "
                                           "See the License tab for details."
                                           "<br><br>"
                                           "Release date : %3 %4<br>"
                                           "Based on Qt v%5<br>"
                                           "Release build no : %6<br></body><html>")
                                   .arg(SK_VERSION)
                                   .arg(__DATE__).arg(__TIME__)
                                   .arg(QT_VERSION_STR + winVer)
                                   .arg(_BUILD_NO_)
                                   .arg(homepage));

    ui->textEdit_license->setPlainText(readAllFile(":/COPYING"));

    ui->textEdit_source->append(tr("<b>Main DSO catalogue</b><br>"));
    int i = 0;
    while (1)
    {
        QString text;

        text = cDSO.getCatalogue(i);
        if (text.isEmpty())
            break;

        ui->textEdit_source->append(text);
        i++;
    }
    QString count = QLocale(QLocale::English).toString((qlonglong)cDSO.dsoHead.numDso);  
    ui->textEdit_source->append(QString(tr("<br>DSO object count : %1")).arg(count));

    ui->textEdit_source->append(tr("<br><b>Star catalogues</b>"));

    ui->textEdit_source->append("<br>The Tycho-2 Catalogue (Hog+ 2000) (Internal)");
    ui->textEdit_source->append("The HST Guide Star Catalogue, Version 1.2 (Lasker+ 1996) (Optional)");
    ui->textEdit_source->append("The PPMXL Catalog (Roeser+ 2010) (Optional)");
    ui->textEdit_source->append("The USNO A2.0 Catalogue (Monet+ 1998) (Optional)");
    ui->textEdit_source->append("The USNO B1.0 Catalog (Monet+ 2003) (Optional)");
    ui->textEdit_source->append("The UCAC4 Catalogue (Zacharias+ 2012) (Optional)");
    ui->textEdit_source->append("The URAT1 Catalog (Zacharias+ 2015) (Optional)");
    ui->textEdit_source->append("The NOMAD Catalog (Zacharias+ 2005) (Optional)");  
    ui->textEdit_source->append("Selection of The General Catalogue of Variable Stars (Samus+ 2007-2013) (Internal)");
    ui->textEdit_source->moveCursor(QTextCursor::Start) ;
    ui->textEdit_source->ensureCursorVisible();

    setAttribute(Qt::WA_TranslucentBackground);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);

    QGraphicsDropShadowEffect *eff = new QGraphicsDropShadowEffect();

    eff->setBlurRadius(4);
    eff->setOffset(0, 0);

    ui->widget->setGraphicsEffect(eff);
}

CAbout::~CAbout()
{
    delete ui;
}

void CAbout::changeEvent(QEvent *e)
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

void CAbout::mouseMoveEvent(QMouseEvent *event)
{
    if (m_moving)
    {
        move(pos() + (event->pos() - m_lastMousePosition));
    }
}

void CAbout::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_moving = true;
        m_lastMousePosition = event->pos();
    }
}

void CAbout::mouseReleaseEvent(QMouseEvent *)
{
    m_moving = false;
}

void CAbout::on_pushButton_clicked()
{
    done(0);
}
