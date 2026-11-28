/***********************************************************************
This file is part of SkytechX Nova, a fork of SkytechX.

Copyright (C) 2013-2018 Pavel Mraz (original SkytechX)
Copyright (C) 2026 SkytechX Nova contributors

SkytechX Nova is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SkytechX Nova is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with SkytechX Nova.  If not, see <http://www.gnu.org/licenses/>.
************************************************************************/

#ifndef SK_CORE_H
#define SK_CORE_H

#include <QtCore>
#include <QtWidgets>

#define ALIGNED(x)   __attribute__ ((aligned (x)))

#include "const.h"
#include "skmath.h"
#include "skmatrix.h"
#include "vecmath.h"
#include "plane.h"
#include "bbox.h"
#include "skutils.h"
#include "skdebug.h"
#include "skfile.h"
#include "cconsole.h"

QString readAllFile(const QString &name);
void writeToFile(const QString &name, const QString &str);
void checkAndCreateFolder(const QString &folder);
void copyFile(const QString &source, const QString &dest);

#endif

