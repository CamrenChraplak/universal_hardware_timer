/*
	universal_hardware_timer_test.h - methods to test timer methods
	Copyright (C) 2025 Camren Chraplak

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef UNIVERSAL_HARDWARE_TIMER_TEST_H
#define UNIVERSAL_HARDWARE_TIMER_TEST_H

#include "universal_hardware_timer.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Tests all timer tests at once
 */
void testUHWT();

/**
 * Tests common functions independent of platform
 */
void uhwtTestCommon();

/**
 * Tests functions pertaining to specified platform
 */
void uhwtTestPlatform();

#ifdef __cplusplus
}
#endif

#endif