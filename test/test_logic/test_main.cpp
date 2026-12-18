// Uji logika murni (tanpa hardware): pio test -e native
#include <unity.h>

#include "palapa/app/interval_timer.hpp"
#include "palapa/app/state_machine.hpp"
#include "palapa/drivers/debouncer.hpp"
#include "palapa/drivers/quadrature.hpp"
#include "palapa/services/safety_service.hpp"

using namespace palapa;

void setUp() {}
void tearDown() {}

// --- Debouncer -------------------------------------------------------------

void test_debouncer_ignores_short_glitch() {
  drivers::Debouncer d(20);
  d.reset(false, 0);
  TEST_ASSERT_FALSE(d.update(true, 10));
  TEST_ASSERT_FALSE(d.update(false, 15));  // glitch 5 ms
  TEST_ASSERT_FALSE(d.update(false, 100));
  TEST_ASSERT_FALSE(d.active());
}

void test_debouncer_accepts_stable_change() {
  drivers::Debouncer d(20);
  d.reset(false, 0);
  TEST_ASSERT_FALSE(d.update(true, 10));
  TEST_ASSERT_FALSE(d.update(true, 29));
  TEST_ASSERT_TRUE(d.update(true, 30));  // 20 ms stabil
  TEST_ASSERT_TRUE(d.active());
  TEST_ASSERT_FALSE(d.update(true, 40));  // tidak berubah lagi
}

void test_debouncer_millis_rollover() {
  drivers::Debouncer d(20);
  d.reset(false, 0xFFFFFFF0u);
  d.update(true, 0xFFFFFFF5u);
  TEST_ASSERT_TRUE(d.update(true, 0x0000000Cu));  // 23 ms melewati overflow
}

// --- Quadrature ------------------------------------------------------------

int32_t run(const uint8_t* states, int n) {
  int32_t count = 0;
  for (int i = 1; i < n; ++i) {
    count += drivers::quadratureStep(states[i - 1], states[i]);
  }
  return count;
}

void test_quadrature_forward_a_leads_b() {
  const uint8_t seq[] = {0b00, 0b10, 0b11, 0b01, 0b00};
  TEST_ASSERT_EQUAL_INT32(4, run(seq, 5));
}

void test_quadrature_reverse() {
  const uint8_t seq[] = {0b00, 0b01, 0b11, 0b10, 0b00};
  TEST_ASSERT_EQUAL_INT32(-4, run(seq, 5));
}

void test_quadrature_invalid_jump_ignored() {
  TEST_ASSERT_EQUAL_INT8(0, drivers::quadratureStep(0b00, 0b11));
  TEST_ASSERT_EQUAL_INT8(0, drivers::quadratureStep(0b01, 0b10));
  TEST_ASSERT_EQUAL_INT8(0, drivers::quadratureStep(0b10, 0b10));
}

// --- IntervalTimer ---------------------------------------------------------

void test_interval_timer_period() {
  app::IntervalTimer t(10);
  TEST_ASSERT_TRUE(t.due(100));   // panggilan pertama langsung jatuh tempo
  TEST_ASSERT_FALSE(t.due(105));
  TEST_ASSERT_TRUE(t.due(110));
  TEST_ASSERT_FALSE(t.due(119));
  TEST_ASSERT_TRUE(t.due(120));
}

// --- StateMachine ----------------------------------------------------------

void test_state_boot_to_idle() {
  app::StateMachine m;
  TEST_ASSERT_EQUAL(app::RobotState::Boot, m.state());
  TEST_ASSERT_EQUAL(app::RobotState::Initialization, m.step({}));
  TEST_ASSERT_EQUAL(app::RobotState::Idle, m.step({}));
  TEST_ASSERT_EQUAL(app::RobotState::Idle, m.step({}));
}

void test_state_estop_overrides_everything() {
  app::StateMachine m;
  m.step({});
  m.step({});
  TEST_ASSERT_EQUAL(app::RobotState::EmergencyStop, m.step({true, true}));
}

void test_state_estop_release_goes_through_initialization() {
  app::StateMachine m;
  m.step({});
  m.step({});
  m.step({true, false});
  TEST_ASSERT_EQUAL(app::RobotState::EmergencyStop, m.step({true, false}));
  TEST_ASSERT_EQUAL(app::RobotState::Initialization, m.step({false, false}));
  TEST_ASSERT_EQUAL(app::RobotState::Idle, m.step({false, false}));
}

void test_state_fault_is_latched() {
  app::StateMachine m;
  m.step({});
  TEST_ASSERT_EQUAL(app::RobotState::Fault, m.step({false, true}));
  TEST_ASSERT_EQUAL(app::RobotState::Fault, m.step({false, false}));
}

void test_state_boot_fault_before_idle() {
  app::StateMachine m;
  TEST_ASSERT_EQUAL(app::RobotState::Fault, m.step({false, true}));
}

// --- SafetyService ---------------------------------------------------------

void test_safety_estop_latches_until_reset() {
  services::SafetyService s;
  services::InputSnapshot in;
  in.estopActive = true;
  s.update(in);
  TEST_ASSERT_TRUE(s.status().estopLatched);
  TEST_ASSERT_FALSE(s.status().actuationAllowed());

  in.estopActive = false;
  s.update(in);
  TEST_ASSERT_TRUE(s.status().estopLatched);  // tetap terkunci
  TEST_ASSERT_TRUE(s.requestEstopReset());
  TEST_ASSERT_FALSE(s.status().estopLatched);
  TEST_ASSERT_TRUE(s.status().actuationAllowed());
}

void test_safety_reset_refused_while_estop_pressed() {
  services::SafetyService s;
  services::InputSnapshot in;
  in.estopActive = true;
  s.update(in);
  TEST_ASSERT_FALSE(s.requestEstopReset());
  TEST_ASSERT_TRUE(s.status().estopLatched);
}

void test_safety_first_fault_kept() {
  services::SafetyService s;
  s.reportFault(services::FaultCode::InitializationFailed);
  s.reportFault(services::FaultCode::None);
  TEST_ASSERT_EQUAL(services::FaultCode::InitializationFailed, s.status().fault);
  TEST_ASSERT_FALSE(s.status().actuationAllowed());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_debouncer_ignores_short_glitch);
  RUN_TEST(test_debouncer_accepts_stable_change);
  RUN_TEST(test_debouncer_millis_rollover);
  RUN_TEST(test_quadrature_forward_a_leads_b);
  RUN_TEST(test_quadrature_reverse);
  RUN_TEST(test_quadrature_invalid_jump_ignored);
  RUN_TEST(test_interval_timer_period);
  RUN_TEST(test_state_boot_to_idle);
  RUN_TEST(test_state_estop_overrides_everything);
  RUN_TEST(test_state_estop_release_goes_through_initialization);
  RUN_TEST(test_state_fault_is_latched);
  RUN_TEST(test_state_boot_fault_before_idle);
  RUN_TEST(test_safety_estop_latches_until_reset);
  RUN_TEST(test_safety_reset_refused_while_estop_pressed);
  RUN_TEST(test_safety_first_fault_kept);
  return UNITY_END();
}
