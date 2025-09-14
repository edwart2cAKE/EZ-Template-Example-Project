#include "main.h"
#include "subsystems.hpp"

// little will
pros::adi::DigitalOut loader('a');

// stopper
pros::adi::DigitalOut stopper('b');

// intake motors
pros::Motor first_stage_intake(-10  , pros::v5::MotorGears::blue,
                               pros::v5::MotorUnits::degrees);
pros::Motor indexer(-8, pros::v5::MotorGears::green,
                    pros::v5::MotorUnits::degrees);
pros::Motor top_scorer(6, pros::v5::MotorGears::green,
                       pros::v5::MotorUnits::degrees);