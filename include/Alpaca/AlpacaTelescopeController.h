/***********************************************************************
This file is part of SkytechX Nova.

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

#ifndef __ALPACA_TELESCOPE_CONTROLLER_H__
#define __ALPACA_TELESCOPE_CONTROLLER_H__

#include "Alpaca/AlpacaDevice.h"
#include "Alpaca/AlpacaController.h"

class AlpacaTelescopeController : public AlpacaController {
public:
    explicit AlpacaTelescopeController(const QUrl& device_url, int client_id);
    virtual ~AlpacaTelescopeController() noexcept = default;

    AlpacaTelescopeController(const AlpacaTelescopeController&) = default;
    AlpacaTelescopeController(AlpacaTelescopeController&&) noexcept = default;
    AlpacaTelescopeController& operator=(const AlpacaTelescopeController&) = default;
    AlpacaTelescopeController& operator=(AlpacaTelescopeController&&) noexcept = default;

    virtual void Setup() override;

    void Connect();

public slots:
    void OnSetupCompleted();

private:
    void ConnectV4();
    void ConnectV3();
};

#endif // __ALPACA_TELESCOPE_CONTROLLER_H__
