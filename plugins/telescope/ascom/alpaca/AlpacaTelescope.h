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

#ifndef __ALPACA_TELESCOPE_H__
#define __ALPACA_TELESCOPE_H__

#include "cteleplugininterface.h"

#include <QtPlugin>
#include <QObject>

class AlpacaTelescope : public CTelePluginInterface {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "Qt.SkytechXNova.CTelePluginInterface")
    Q_INTERFACES(CTelePluginInterface)

public:
    void init(void) override;
    void stop(void) override;
    void setRefresh(int ms) override;
    QString getName(void) override;
    bool setup(QWidget *parent, bool parkAtExit = true) override;
    bool connectDev(QWidget *parent) override;
    bool disconnectDev(QWidget *parent, bool park = true) override;
    bool slewTo(double ra, double dec) override;
    bool syncTo(double ra, double dec) override;
    bool isRADecValid() override;
    int  getAttributes() override;
    bool isSlewing() override;
    int equatorialCoordinateType() override;

    QString getTelescope() override;

    bool setDriverProperty(const QString &name, QVariant value) override;
    bool getDriverProperty(const QString &name, QVariant &value) override;

    bool getAxisRates(QVector<double> &raRate, QVector<double> &decRate) override;
    bool moveAxis(int axis, double rate) override;

    bool setObserverLocation(double lon, double lat, double elev) override;
    bool getObserverLocation(double &lon, double &lat, double &elev) override;

signals:
    void sigConnected(bool connected);
    void sigUpdate(double, double);
};

#endif // __ALPACA_TELESCOPE_H__
