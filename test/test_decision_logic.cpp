#include <unity.h>
#include "alarm.h"
#include "input.h"
#include "system_state.h"
#include "../lib/decision_logic/decision_logic.cpp"

void setUp() {}
void tearDown() {}

void test_alarm_below_lower_limit() { TEST_ASSERT_EQUAL(AlarmState::LOW_TEMPERATURE, evaluateTemperature(17.9f)); }
void test_alarm_exact_lower_limit() { TEST_ASSERT_EQUAL(AlarmState::NORMAL, evaluateTemperature(18.0f)); }
void test_alarm_normal_value() { TEST_ASSERT_EQUAL(AlarmState::NORMAL, evaluateTemperature(24.0f)); }
void test_alarm_exact_upper_limit() { TEST_ASSERT_EQUAL(AlarmState::NORMAL, evaluateTemperature(30.0f)); }
void test_alarm_above_upper_limit() { TEST_ASSERT_EQUAL(AlarmState::HIGH_TEMPERATURE, evaluateTemperature(30.1f)); }

void test_navigation_clockwise_sequence() {
    TEST_ASSERT_EQUAL(DisplayMode::HUMIDITY, nextDisplayMode(DisplayMode::TEMPERATURE));
    TEST_ASSERT_EQUAL(DisplayMode::LIGHT, nextDisplayMode(DisplayMode::HUMIDITY));
}
void test_navigation_clockwise_wraparound() { TEST_ASSERT_EQUAL(DisplayMode::TEMPERATURE, nextDisplayMode(DisplayMode::MOTION)); }
void test_navigation_reverse_sequence() { TEST_ASSERT_EQUAL(DisplayMode::TEMPERATURE, previousDisplayMode(DisplayMode::HUMIDITY)); }
void test_navigation_reverse_wraparound() { TEST_ASSERT_EQUAL(DisplayMode::MOTION, previousDisplayMode(DisplayMode::TEMPERATURE)); }

void test_state_active_no_timeout() { TEST_ASSERT_EQUAL(RoomState::ACTIVE, evaluateSystemState(RoomState::ACTIVE, false, 14)); }
void test_state_active_timeout() { TEST_ASSERT_EQUAL(RoomState::INACTIVE, evaluateSystemState(RoomState::ACTIVE, false, 15)); }
void test_state_inactive_no_motion() { TEST_ASSERT_EQUAL(RoomState::INACTIVE, evaluateSystemState(RoomState::INACTIVE, false, 30)); }
void test_state_inactive_motion() { TEST_ASSERT_EQUAL(RoomState::ACTIVE, evaluateSystemState(RoomState::INACTIVE, true, 30)); }

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_alarm_below_lower_limit);
    RUN_TEST(test_alarm_exact_lower_limit);
    RUN_TEST(test_alarm_normal_value);
    RUN_TEST(test_alarm_exact_upper_limit);
    RUN_TEST(test_alarm_above_upper_limit);
    RUN_TEST(test_navigation_clockwise_sequence);
    RUN_TEST(test_navigation_clockwise_wraparound);
    RUN_TEST(test_navigation_reverse_sequence);
    RUN_TEST(test_navigation_reverse_wraparound);
    RUN_TEST(test_state_active_no_timeout);
    RUN_TEST(test_state_active_timeout);
    RUN_TEST(test_state_inactive_no_motion);
    RUN_TEST(test_state_inactive_motion);
    return UNITY_END();
}
