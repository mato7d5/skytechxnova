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

#ifndef ELP2000_H
#define ELP2000_H

class ELP2000
{
public:
  ELP2000();

  double EclipticLongitude(double JD);
  double EclipticLatitude(double JD);
  double RadiusVector(double JD);

  void EclipticRectangularCoordinates(double JD, double *data);

  void solve(double jd, double *data);
};

#endif // ELP2000_H
