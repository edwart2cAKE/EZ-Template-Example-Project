#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"
#include "intake.hpp"

extern Drive chassis;
extern pros::Controller master;

// Your motors, sensors, etc. should go here.  Below are examples

// inline pros::Motor intake(1);
// inline pros::adi::DigitalIn limit_switch('A');

extern pros::Motor first_stage_intake;
extern pros::Motor indexer;
extern pros::Motor top_scorer;

extern pros::adi::DigitalOut loader;
extern pros::adi::DigitalOut stopper;

