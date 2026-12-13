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

#include "clineeditcomp.h"

#include <QCompleter>

CLineEditComp::CLineEditComp(QWidget *parent) :
    QLineEdit(parent)
{
    m_completer = new QCompleter();
    m_model = new QStringListModel();

    m_completer->setModel(m_model);
    m_completer->setMaxVisibleItems(16);
    m_completer->setCaseSensitivity(Qt::CaseInsensitive);
    m_completer->setCompletionMode(QCompleter::PopupCompletion);
    m_completer->setFilterMode(Qt::MatchContains );

    setCompleter(m_completer);

    m_max = 1000;
}

//////////////////////////////////////////////////
void CLineEditComp::setMaxCompleterWords(int nMax)
//////////////////////////////////////////////////
{
    m_max = nMax;
}

/////////////////////////////////////////
void CLineEditComp::addWord(QString word)
/////////////////////////////////////////
{
    QStringList list = m_model->stringList();

    if (!list.contains(word, Qt::CaseInsensitive))
    {
        list << word;
    }
    else
    {
        return;
    }

    while (1)
    {
        if (list.count() > m_max)
            list.removeFirst();
        else
            break;
    }

    m_model->setStringList(list);
}

void CLineEditComp::addWords(QStringList words)
{   
    foreach (QString word, words)
    {
        addWord(word);
    }
}

void CLineEditComp::addWordsAlways(QStringList words)
{
    QStringList list = m_model->stringList();
    m_model->setStringList(list + words);
}

void CLineEditComp::removeWords()
{
    m_model->setStringList(QStringList());
}

