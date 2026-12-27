// Tests for lib/heating, written from the rules in README.md.
// The numbers are typed in on purpose instead of taken from heating.c,
// so a wrong limit in the code makes a test fail.
#include <unity.h>
#include <math.h>
#include "heating.h"

#define FIVE_MIN 300000u
#define TARGET   21.0f

void setUp(void) {}
void tearDown(void) {}

// ---- R1: invalid readings ----

static void check_fault(float temp)
{
    heating_t h = { HEATING, 0 };
    TEST_ASSERT_FALSE(heating_update(&h, temp, TARGET, 1000));
    TEST_ASSERT_EQUAL(FAULT, h.state);
}

void test_R1_nan_turns_off(void)          { check_fault(NAN); }
void test_R1_below_0_turns_off(void)      { check_fault(-0.1f); }
void test_R1_above_40_turns_off(void)     { check_fault(40.1f); }
void test_R1_ds18b20_error_values(void)   { check_fault(-127.0f); check_fault(85.0f); }

void test_R1_0_and_40_are_valid(void)
{
    heating_t h = { IDLE, 0 };
    heating_update(&h, 0.0f, TARGET, 1000);
    TEST_ASSERT_EQUAL(IDLE, h.state);
    heating_update(&h, 40.0f, TARGET, 1000);
    TEST_ASSERT_EQUAL(IDLE, h.state);
}

// ---- R3: too hot ----

void test_R3_above_25_turns_off(void)
{
    // target 30, so only the overheat rule can turn it off
    heating_t h = { HEATING, 0 };
    TEST_ASSERT_FALSE(heating_update(&h, 25.1f, 30.0f, FIVE_MIN));
    TEST_ASSERT_EQUAL(IDLE, h.state);
}

void test_R3_exactly_25_keeps_heating(void)
{
    heating_t h = { HEATING, 0 };
    TEST_ASSERT_TRUE(heating_update(&h, 25.0f, 30.0f, FIVE_MIN));
}

// ---- R4: at least 5 minutes between normal changes ----

void test_R4_turning_on_waits_5_min(void)
{
    heating_t h = { IDLE, 0 };
    TEST_ASSERT_FALSE(heating_update(&h, 18.0f, TARGET, FIVE_MIN - 1));
    TEST_ASSERT_TRUE(heating_update(&h, 18.0f, TARGET, FIVE_MIN));
}

void test_R4_turning_off_waits_5_min(void)
{
    heating_t h = { HEATING, 0 };
    TEST_ASSERT_TRUE(heating_update(&h, 22.0f, TARGET, FIVE_MIN - 1));
    TEST_ASSERT_FALSE(heating_update(&h, 22.0f, TARGET, FIVE_MIN));
}

void test_R4_every_change_restarts_the_wait(void)
{
    heating_t h = { IDLE, 0 };
    uint32_t on_at  = FIVE_MIN;
    uint32_t off_at = on_at + FIVE_MIN;
    TEST_ASSERT_TRUE(heating_update(&h, 18.0f, TARGET, on_at));
    TEST_ASSERT_TRUE(heating_update(&h, 22.0f, TARGET, off_at - 1));
    TEST_ASSERT_FALSE(heating_update(&h, 22.0f, TARGET, off_at));
    TEST_ASSERT_FALSE(heating_update(&h, 18.0f, TARGET, off_at + FIVE_MIN - 1));
    TEST_ASSERT_TRUE(heating_update(&h, 18.0f, TARGET, off_at + FIVE_MIN));
}

void test_R4_works_when_millis_overflows(void)
{
    heating_t h = { IDLE, 4294967000u };   // 296 ms before the overflow
    TEST_ASSERT_FALSE(heating_update(&h, 18.0f, TARGET, 1000));
    TEST_ASSERT_TRUE(heating_update(&h, 18.0f, TARGET, FIVE_MIN - 296));
}

// ---- R5: safety shutdowns skip the wait, turning back on does not ----

void test_R5_fault_is_immediate_then_waits(void)
{
    heating_t h = { HEATING, 1000 };
    TEST_ASSERT_FALSE(heating_update(&h, NAN, TARGET, 2000));
    TEST_ASSERT_FALSE(heating_update(&h, 18.0f, TARGET, 2000 + FIVE_MIN - 1));
    TEST_ASSERT_TRUE(heating_update(&h, 18.0f, TARGET, 2000 + FIVE_MIN));
}

void test_R5_overheat_is_immediate_then_waits(void)
{
    heating_t h = { HEATING, 1000 };
    TEST_ASSERT_FALSE(heating_update(&h, 26.0f, TARGET, 2000));
    TEST_ASSERT_FALSE(heating_update(&h, 18.0f, TARGET, 2000 + FIVE_MIN - 1));
    TEST_ASSERT_TRUE(heating_update(&h, 18.0f, TARGET, 2000 + FIVE_MIN));
}

void test_R5_repeated_fault_does_not_restart_wait(void)
{
    heating_t h = { HEATING, 0 };
    heating_update(&h, NAN, TARGET, 1000);
    heating_update(&h, NAN, TARGET, 200000);
    TEST_ASSERT_EQUAL_UINT32(1000, h.last_change_ms);
}

// ---- R6: off for 5 minutes after a restart ----

void test_R6_stays_off_after_restart(void)
{
    heating_t h = { IDLE, 0 };             // how main.cpp must start it
    for (uint32_t t = 0; t < FIVE_MIN; t += 1000)
        TEST_ASSERT_FALSE(heating_update(&h, 10.0f, TARGET, t));
}

// ---- R7: a cleared fault goes to IDLE, not straight to HEATING ----

void test_R7_short_fault_returns_to_idle(void)
{
    heating_t h = { FAULT, 1000 };
    TEST_ASSERT_FALSE(heating_update(&h, 18.0f, TARGET, 2000));
    TEST_ASSERT_EQUAL(IDLE, h.state);
}

void test_R7_long_fault_returns_to_idle(void)
{
    // the boiler has already been off for more than 5 minutes
    heating_t h = { FAULT, 0 };
    heating_update(&h, 18.0f, TARGET, 2 * FIVE_MIN);
    TEST_ASSERT_EQUAL(IDLE, h.state);
}

// ---- Control logic: hysteresis ----

void test_hysteresis_turns_on_below_20_7(void)
{
    heating_t h = { IDLE, 0 };
    TEST_ASSERT_FALSE(heating_update(&h, 20.75f, TARGET, FIVE_MIN));
    TEST_ASSERT_TRUE(heating_update(&h, 20.65f, TARGET, FIVE_MIN));
}

void test_hysteresis_turns_off_above_21_3(void)
{
    heating_t h = { HEATING, 0 };
    TEST_ASSERT_TRUE(heating_update(&h, 21.25f, TARGET, FIVE_MIN));
    TEST_ASSERT_FALSE(heating_update(&h, 21.35f, TARGET, FIVE_MIN));
}

void test_hysteresis_keeps_state_at_target(void)
{
    heating_t on  = { HEATING, 0 };
    heating_t off = { IDLE, 0 };
    TEST_ASSERT_TRUE(heating_update(&on, TARGET, TARGET, FIVE_MIN));
    TEST_ASSERT_FALSE(heating_update(&off, TARGET, TARGET, FIVE_MIN));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_R1_nan_turns_off);
    RUN_TEST(test_R1_below_0_turns_off);
    RUN_TEST(test_R1_above_40_turns_off);
    RUN_TEST(test_R1_ds18b20_error_values);
    RUN_TEST(test_R1_0_and_40_are_valid);
    RUN_TEST(test_R3_above_25_turns_off);
    RUN_TEST(test_R3_exactly_25_keeps_heating);
    RUN_TEST(test_R4_turning_on_waits_5_min);
    RUN_TEST(test_R4_turning_off_waits_5_min);
    RUN_TEST(test_R4_every_change_restarts_the_wait);
    RUN_TEST(test_R4_works_when_millis_overflows);
    RUN_TEST(test_R5_fault_is_immediate_then_waits);
    RUN_TEST(test_R5_overheat_is_immediate_then_waits);
    RUN_TEST(test_R5_repeated_fault_does_not_restart_wait);
    RUN_TEST(test_R6_stays_off_after_restart);
    RUN_TEST(test_R7_short_fault_returns_to_idle);
    RUN_TEST(test_R7_long_fault_returns_to_idle);
    RUN_TEST(test_hysteresis_turns_on_below_20_7);
    RUN_TEST(test_hysteresis_turns_off_above_21_3);
    RUN_TEST(test_hysteresis_keeps_state_at_target);
    return UNITY_END();
}
