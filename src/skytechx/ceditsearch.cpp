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

#include "ceditsearch.h"

#include <QLayout>
#include <QDebug>

CEditSearch::CEditSearch(QWidget *parent) :
    QWidget(parent)
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    m_edit = new QLineEdit();
    m_pbNext = new QPushButton(">");

    layout->addWidget(m_edit);
    layout->addWidget(m_pbNext);
    layout->setContentsMargins(0, 0, 0, 0);

    m_pbNext->setMaximumWidth(32);
    m_pbNext->setDisabled(true);
    m_pbNext->setToolTip(tr("Find next"));

    connect(m_edit, SIGNAL(textChanged(QString)), this, SLOT(slotTextChanged(QString)));
    connect(m_pbNext, SIGNAL(clicked()), this, SLOT(slotNextClicked()));
}

void CEditSearch::slotTextChanged(const QString &text)
{
    m_pbNext->setDisabled(text.isEmpty());

    if (!text.isEmpty())
    {
        sigSearchChanged(text);
    }
}

void CEditSearch::slotNextClicked()
{
    sigSearchNext(m_edit->text());
}
