#include "intake.hpp"

#include <cstdlib>

#include "subsystems.hpp"

int desired_power = 0;
bool jammed = false;
bool start_jamming = false;
int prev_jam_timer = 0;

void set_intake(int power) {
  desired_power = power;
}

void intake_task() {
  while (true) {
    bool is_jamming = (first_stage_intake.get_current_draw() > 0.7 * first_stage_intake.get_current_limit() && abs(first_stage_intake.get_actual_velocity()) < 10 && desired_power != 0);

    // detect start of jamming
    if (is_jamming && !jammed) {
      start_jamming = true;
      prev_jam_timer = pros::millis();
    }
    // detect end of jamming while in 500 ms timer
    else if (!is_jamming && start_jamming) {
      jammed = false;
      start_jamming = false;
    }
    // flag start of jamming for 500 ms
    if (start_jamming && pros::millis() - prev_jam_timer > 500) {
      jammed = true;
      start_jamming = false;
    }
    if (jammed) {
      first_stage_intake.move(-127);
      pros::delay(200);
    } else {
      first_stage_intake.move(desired_power);
    }
    pros::delay(ez::util::DELAY_TIME);
  }
}

void intake_control() {
  top_scorer.move(0);
  set_intake(0);
  indexer.move(0);
  if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
    set_intake(-127);
    indexer.move(-127);
    top_scorer.move(-127);
  }
  if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
    set_intake(127);
    indexer.move(127);
    top_scorer.move(127);
  }
  if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {  // score top
    set_intake(127);
    indexer.move(127);
    top_scorer.move(127);
    stopper.set_value(true);
  } else {
    stopper.set_value(false);
  }
  if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {  // score middle
    set_intake(127);
    indexer.move(-127);
    top_scorer.move(0);
  }
}
