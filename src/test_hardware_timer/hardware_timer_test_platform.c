/*
	hardware_timer_test_platform.c - tests platform timer methods
	Copyright (C) 2026 Camren Chraplak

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

#include "hardware_timer_test_priv.h"

/**
 * Tests 'uhwtInitTimer'
 */
void testInitTimer() {
	if (uhwtTimerInitialized(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtInitTimer(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtTimerInitialized(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtDeconstructTimer(VALID_TIMER)) {
		TEST_FAIL();
	}
	TEST_PASS();
}

/**
 * Tests 'uhwtDeconstructTimer'
 */
void testDeconstructTimer() {
	if (!uhwtInitTimer(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtTimerInitialized(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtDeconstructTimer(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (uhwtTimerInitialized(VALID_TIMER)) {
		TEST_FAIL();
	}
	TEST_PASS();
}

/**
 * Tests 'uhwtStartTimer'
 */
void testStartTimer() {

	uhwt_timer_t timer = VALID_TIMER;

	if (!uhwtSetupTimer(&timer, VALID_FREQ, &emptyFunction, NULL)) {
		TEST_FAIL();
	}
	if (uhwtTimerStarted(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtStartTimer(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtTimerStarted(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtStopTimer(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (uhwtTimerStarted(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtDeconstructTimer(VALID_TIMER)) {
		TEST_FAIL();
	}

	TEST_PASS();
}

/**
 * Tests 'uhwtGetStats'
 */
void testGetStats() {
	uhwt_timer_t timer = INVALID_TIMER;
	uhwt_prescalar_t scalar = VALID_SCALAR;
	uhwt_timertick_t timerTicks = VALID_TICKS;

	// invalid timer
	if (!uhwtGetStats(&timer, VALID_FREQ, &scalar, &timerTicks)) {
		TEST_FAIL();
	}
	if (!uhwtValidTimer(timer)) {
		TEST_FAIL();
	}

	// valid: unclaimed and not started
	timer = VALID_TIMER;
	if (!uhwtGetStats(&timer, VALID_FREQ, &scalar, &timerTicks)) {
		TEST_FAIL();
	}
	if (timer != VALID_TIMER) {
		TEST_FAIL();
	}

	// valid: claimed and not started
	timer = VALID_TIMER;
	if (!uhwtClaimTimer(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtGetStats(&timer, VALID_FREQ, &scalar, &timerTicks)) {
		TEST_FAIL();
	}
	if (timer != VALID_TIMER) {
		TEST_FAIL();
	}

	// valid claimed and started
	timer = VALID_TIMER;
	uhwtSetTimerInitialized(VALID_TIMER);
	uhwtSetTimerStarted(VALID_TIMER);
	if (uhwtGetStats(&timer, VALID_FREQ, &scalar, &timerTicks)) {
		TEST_FAIL();
	}
	
	// valid: unclaimed and started
	timer = VALID_TIMER;
	if (!uhwtUnclaimTimer(VALID_TIMER)) {
		TEST_FAIL();
	}
	if (!uhwtGetStats(&timer, VALID_FREQ, &scalar, &timerTicks)) {
		TEST_FAIL();
	}
	if (timer == VALID_TIMER || timer == INVALID_TIMER) {
		TEST_FAIL();
	}

	uhwtSetTimerStopped(VALID_TIMER);
	uhwtSetTimerDeconstructed(VALID_TIMER);

	TEST_PASS();
}

/**
 * Tests 'uhwtGetClosestStats'
 */
void testGetClosestStats() {
	#ifdef UHWT_CONFIGS_NOT_EQUAL
		TEST_IGNORE_MESSAGE("'uhwtGetClosestStats' same as 'uhwtGetStats'");
	#else
		// invalid timer
		
	#endif
}

#if !defined(ENOUGH_FREQ) && !defined(ENOUGH_TIMERS)
	memCharString passTimerIgnore[] = {"Ignoring platform timer tests"};

	void passTimers() {
		TEST_IGNORE_MESSAGE(passTimerIgnore);
	}
#endif

void uhwtTestPlatform() {
	UHWT_SET_FILE_NAME("hardware_timer_test_platform.c");

	#if !defined(ENOUGH_FREQ) && !defined(ENOUGH_TIMERS)
		RUN_TEST(&passTimers);
	#else
		if (testValidDefaults()) {
			RUN_TEST(&testInitTimer);
			RUN_TEST(&testDeconstructTimer);
			RUN_TEST(&testStartTimer);
			RUN_TEST(&testGetStats);
			RUN_TEST(&testGetClosestStats);
		}
		else {
			RUN_TEST(&displayDefaultError);
		}
	#endif
}