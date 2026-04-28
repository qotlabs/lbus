// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>
// SPDX-FileContributor: Ivan Bobrov

#include "quadrant_diode.h"

using namespace lbus;

namespace
{

#pragma pack(1)
struct RawDifference // Offset 0x20U for X and 0x30U for Y channel
{
	int32_t current;
	int32_t avg01;
	int32_t avg1;
	int32_t avg10;
};
#pragma pack()

} // namespace

void QuadrantDiode::getDifference(Difference &d, bool vertical) const
{
	RawDifference raw;
	read(&raw, 0, (vertical ^ rotate90) ? 0x30U : 0x20U);
	d.current = scale * raw.current;
	d.avg01 = scale * raw.avg01;
	d.avg1 = scale * raw.avg1;
	d.avg10 = scale * raw.avg10;
}
