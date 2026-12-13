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

#ifndef __BUILD_DEF_H
#define __BUILD_DEF_H

#include "build_inc.h"

#define _BUILD_NO_       DEF_BUILD_NO
#define _BUILD_YEAR_     2026

#define SK_APP_NAME      "SkytechX Nova"
#define SK_VERSION       "0.1.0 Beta"
#define SK_COPYRIGHT     "Copyright (C) 2026 SkytechX Nova contributors"
#define SK_AUTHOR        "Martin Mančuška"
#define SK_AUTHOR_EMAIL  "martin@martin-in.space"

// Home page and update server of SkytechX Nova.
// Leave empty to hide the "home page" action and disable the version check.
// The version check expects <SK_UPDATE_URL>/version/lastversion.xml
#define SK_HOMEPAGE      ""
#define SK_UPDATE_URL    ""

// Original (no longer maintained) SkytechX project
#define SK_ORIGINAL_NAME    "SkytechX"
#define SK_ORIGINAL_AUTHOR  "Pavel Mráz"
#define SK_ORIGINAL_YEARS   "2013-2018"
#define SK_ORIGINAL_WEB     "http://www.skytechx.eu"
#define SK_ORIGINAL_SOURCE  "https://github.com/PavelMr/skytechx"

// pri nove verzi odstranit SK_DEBUG_IN_RELEASE v debug.h a definovat QT_NO_DEBUG_OUTPUT

#endif
