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

#include "csearchwidget.h"
#include "ui_csearchwidget.h"

#include <QDebug>

CSearchWidget::CSearchWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CSearchWidget)
{
    ui->setupUi(this);
}

CSearchWidget::~CSearchWidget()
{
    delete ui;
}

void CSearchWidget::setModel(QSortFilterProxyModel *model, int column)
{
    m_model = model;
    m_column = column;
}

void CSearchWidget::on_lineEdit_textChanged(const QString &arg1)
{
    m_row = 0;
    m_text = arg1;

    if (m_text.isEmpty())
    {
        return;
    }

    m_row = findItem(arg1, 0);
    if (m_row != -1)
    {
        QModelIndex index = m_model->index(m_row, m_column);
        emit sigSetSelection(index);
    }
}

int CSearchWidget::findItem(const QString &text, int fromRow)
{
    for (int i = fromRow; i < m_model->rowCount(); i++)
    {
        QModelIndex index = m_model->index(i, m_column);
        QString itemText = index.data().toString();

        if (itemText.contains(text, Qt::CaseInsensitive))
        {
            return i;
        }
    }

    return -1;
}

void CSearchWidget::on_pb_search_clicked()
{
    if (m_text.isEmpty())
    {
        return;
    }

    m_row++;
    m_row = findItem(m_text, m_row);
    if (m_row != -1)
    {
        QModelIndex index = m_model->index(m_row, m_column);
        emit sigSetSelection(index);
    }
    else
    {
        m_row = 0;
    }
}
