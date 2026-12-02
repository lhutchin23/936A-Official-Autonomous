#include "rw-config.h"

// IMPORTANT: Remember to add respective function declarations to include/rw-config.h
// Then add each routine to the auton selector with addAuton() in runPreAutonomous() (src/rw-user.cpp)
// Format: returnType functionName() { code }

void exampleAuton() {
  // Use this for tuning linear and turn pid
  driveTo(60, 3000);
  turnToAngle(90, 2000);
  turnToAngle(135, 2000);
  turnToAngle(150, 2000);
  turnToAngle(160, 2000);
  turnToAngle(165, 2000);
  turnToAngle(0, 2000);
  driveTo(-60, 3000);
}

void exampleAuton2() {
  moveToPoint(24, 24, 1, 2000, false);
  moveToPoint(48, 48, 1, 2000, true);
  moveToPoint(24, 24, -1, 2000, true);
  moveToPoint(0, 0, 1, 2000, true);
  correct_angle = 0;
  driveTo(24, 2000, false, 8);
  turnToAngle(90, 800, false);
  turnToAngle(180, 800, true);
}

/*
 * asyncExample
 * Shows background motions: start a move, run the intake while it drives, and stop it early with a sensor.
 */
void asyncExample() {
  setPose(0, 0, 0);

  // Start driving in the background, then start the intake 12 inches into the move
  runAsync([]{ moveToPoint(0, 48, 1, 3000); });
  waitUntilTraveled(12);
  intake_motor.move_voltage(12000);

  // Stop the move early once the intake sensor sees an object
  while (isMotionRunning() && intake_distance.get() >= 50) {
    pros::delay(5);
  }
  cancelMotion();
  waitForMotion();
  intake_motor.brake();

  // Turn around and drive back
  runAsync([]{
    turnToAngle(180, 1500);
    moveToPoint(0, 0, 1, 3000);
  });
  waitForMotion();
}

/*
 * pathExample
 * Drives a smooth S-curve with pure pursuit, then backs along it with RAMSETE.
 * Paths use field coordinates, so the auton starts with setPose().
 */
void pathExample() {
  setPose(-36, -60, 0);
  Path out = pathFromPoints({{-36, -60}, {-36, -32}, {-12, -22}, {12, -30}, {34, -24}});
  followPath(out, 5000);
  Path back = pathFromPoints({{34, -24}, {12, -30}, {-12, -22}, {-36, -32}, {-36, -52}});
  followPathRamsete(back, 5000, true);
}

/*
 * profiledExample
 * Straight drives and turns with motion profiles: they speed up and slow down smoothly.
 */
void profiledExample() {
  driveProfiled(36, 3000);
  turnProfiled(90, 2000);
  driveProfiled(24, 3000);
  turnProfiled(0, 2000);
  driveProfiled(-36, 3000);
}

void competitiveAutonomous() {

  // --------------------------------------------------------
  // STARTING POSITION
  // --------------------------------------------------------

  // setPose(x, y, heading)
  // x       = Starting X coordinate
  // y       = Starting Y coordinate
  // heading = Starting heading in degrees

  setPose(-0.075, -62.725, 0);

  // --------------------------------------------------------
  // 1. DRIVE STRAIGHT
  // --------------------------------------------------------

  // driveTo(distance, time_limit, exit, max_output)
  //
  // distance    = Inches (+ forward, - backward)
  // time_limit  = Maximum movement time in milliseconds
  // exit        = true: stop at target; false: chain next move
  // max_output  = Maximum motor voltage (default 12 V)


  // --------------------------------------------------------
  // 2. TURN TO HEADING
  // --------------------------------------------------------

  // turnToAngle(angle, time_limit, exit, max_output)
  //
  // angle       = Absolute target heading in degrees
  // time_limit  = Maximum movement time in milliseconds
  // exit        = true: stop at target; false: chain next move
  // max_output  = Maximum motor voltage (default 12 V)

  // Optional turn direction:
  // turnToAngle(angle, clockwise, time_limit)
  // clockwise       = Force clockwise (right) turn
  // counterclockwise = Force counterclockwise (left) turn


  // --------------------------------------------------------
  // 3. TURN TO FACE A POINT
  // --------------------------------------------------------

  // turnToPoint(x, y, dir, time_limit, exit, max_output)
  //
  // x           = Target X coordinate
  // y           = Target Y coordinate
  // dir         = 1: face target forwards
  //              -1: face target backwards
  // time_limit  = Maximum movement time in milliseconds
  // exit        = true: stop at target; false: chain next move
  // max_output  = Maximum motor voltage (default 12 V)


  // --------------------------------------------------------
  // 4. MOVE TO A POINT
  // --------------------------------------------------------

  // moveToPoint(x, y, dir, time_limit, exit,
  //             max_output, overturn)
  //
  // x           = Target X coordinate
  // y           = Target Y coordinate
  // dir         = 1: drive forwards
  //              -1: drive backwards
  // time_limit  = Maximum movement time in milliseconds
  // exit        = true: stop at target; false: chain next move
  // max_output  = Maximum motor voltage (default 12 V)
  // overturn    = Whether the robot may turn more than
  //               90 degrees to reach the target


  // --------------------------------------------------------
  // 5. BOOMERANG
  // --------------------------------------------------------

  // boomerang(x, y, dir, angle, dlead, time_limit,
  //           exit, max_output, overturn)
  //
  // x           = Target X coordinate
  // y           = Target Y coordinate
  // dir         = 1: approach forwards
  //              -1: approach backwards
  // angle       = Final target heading in degrees
  // dlead       = Turning lead distance
  // time_limit  = Maximum movement time in milliseconds
  // exit        = true: stop at target; false: chain next move
  // max_output  = Maximum motor voltage (default 12 V)
  // overturn    = Whether the robot may turn more than
  //               90 degrees to reach the target


  // --------------------------------------------------------
  // 6. SWING TURN
  // --------------------------------------------------------

  // swing(angle, dir, time_limit)
  //
  // angle       = Target heading in degrees
  // dir         = 1: forward orientation
  //              -1: backward orientation
  // time_limit  = Maximum movement time in milliseconds


  // --------------------------------------------------------
  // 7. DRIVE IN AN ARC
  // --------------------------------------------------------

  // curveCircle(angle, radius, time_limit)
  //
  // angle       = Arc angle in degrees
  // radius      = Arc radius in inches
  //               Positive: curve right
  //               Negative: curve left
  // time_limit  = Maximum movement time in milliseconds


  // --------------------------------------------------------
  // 8. MOTION PROFILING
  // --------------------------------------------------------

  // driveProfiled(distance, time_limit, exit)
  //
  // distance    = Inches (+ forward, - backward)
  // time_limit  = Maximum movement time in milliseconds
  // exit        = true: stop at target; false: chain next move


  // turnProfiled(angle, time_limit, exit)
  //
  // angle       = Absolute target heading in degrees
  // time_limit  = Maximum movement time in milliseconds
  // exit        = true: stop at target; false: chain next move
  //
  // Optional direction:
  // turnProfiled(angle, clockwise, time_limit)


  // --------------------------------------------------------
  // 9. ASYNCHRONOUS MOVEMENT
  // --------------------------------------------------------

  // runAsync([] {
  //     MOVEMENT COMMANDS
  // });
  //
  // Starts movement in the background while the main
  // autonomous routine continues executing.


  // waitUntilTraveled(distance)
  // distance = Inches travelled during the background move


  // waitUntilTurned(degrees)
  // degrees = Amount of turning during the background move


  // waitUntilNear(x, y, radius)
  // x      = Target X coordinate
  // y      = Target Y coordinate
  // radius = Distance from target at which to continue


  // waitForMotion()
  // Wait until the background movement finishes


  // isMotionRunning()
  // Returns whether a background movement is running


  // cancelMotion()
  // Cancels the current background movement


  // --------------------------------------------------------
  // 10. HOLONOMIC MOVEMENT
  // NOT PHYSICAL SIDEWAYS MOVEMENT ON YOUR TANK DRIVE
  // --------------------------------------------------------

  // strafe(distance, time_limit, exit, max_output)
  //
  // distance    = Sideways distance in inches
  //               Positive: right
  //               Negative: left
  // time_limit  = Maximum movement time in milliseconds
  // exit        = true: stop; false: chain next move
  // max_output  = Maximum motor voltage


  // strafeToPose(x, y, heading, time_limit)
  //
  // x           = Target X coordinate
  // y           = Target Y coordinate
  // heading     = Final heading in degrees
  // time_limit  = Maximum movement time in milliseconds


  // driveHolonomic(forward_volts, strafe_volts, turn_volts)
  //
  // forward_volts = Forward motor voltage
  // strafe_volts  = Sideways motor voltage
  // turn_volts    = Turning motor voltage


  // --------------------------------------------------------
  // 11. MOTION CHAINING
  // --------------------------------------------------------

  // For compatible motion functions:
  // exit = false: finish early while still moving
  // exit = true: finish and stop at target
  //
  // Chaining reduces unnecessary stops between movements.


  // --------------------------------------------------------
  // 12. MECHANISM CONTROL (PROS)
  // --------------------------------------------------------

  // intake_motor.move(127);
  // Motor command: -127 to 127

  // intake_motor.move(0);
  // Stop motor

  // intake_motor.move_voltage(12000);
  // Apply voltage in millivolts

  // intake_motor.brake();
  // Stop using the configured brake mode


  // --------------------------------------------------------
  // END AUTONOMOUS
  // --------------------------------------------------------

  Path drawn = pathFromJerryIO(R"(
    -0.075, -62.725, 82.93
    -0.074, -60.725, 79.809
    -0.27, -58.736, 76.563
    -0.711, -56.787, 73.173
    -1.459, -54.936, 69.621
    -2.537, -53.256, 68.596
    -3.925, -51.821, 71.937
    -5.55, -50.66, 70.506
    -7.331, -49.754, 66.809
    -9.207, -49.064, 62.894
    -11.135, -48.536, 58.718
    -13.095, -48.135, 54.221
    -15.071, -47.827, 49.315
    -17.056, -47.589, 43.863
    -19.048, -47.404, 37.63
    -21.042, -47.256, 30.133
    -23.038, -47.134, 20
    -23.709, -47.096, 0
    -23.709, -47.096, 0
    -43.678, -45.98, 0
    endData
    127
    100
    200
    -0.075, -62.725, 0.496, -49.383, -9.605, -47.858, -23.709, -47.096
    #PATH.JERRYIO-DATA {"appVersion":"0.11.0","format":"LemLib v0.5","gc":{"robotWidth":13.7,"robotHeight":15,"robotIsHolonomic":false,"showRobot":true,"uol":2.54,"pointDensity":2,"controlMagnetDistance":1.968503937007874,"fieldImage":{"displayName":"V5RC 2027 - Override","signature":"V5RC-Override-H2H-TopDownHighlighted-TileColor66_71","origin":{"__type":"built-in"}},"coordinateSystem":"VEX Gaming Positioning System"},"paths":[{"segments":[{"controls":[{"uid":"wsr2mZBG9B","x":-0.07543977521714068,"y":-62.724730621846554,"lock":false,"visible":true,"heading":0,"__type":"end-point"},{"uid":"AYRlejsUBP","x":0.49634190687209595,"y":-49.383158039764545,"lock":false,"visible":true,"__type":"control"},{"uid":"tV4ebNMUV1","x":-9.605134476704286,"y":-47.858406887526606,"lock":false,"visible":true,"__type":"control"},{"uid":"R3ANbEgB5l","x":-23.709082634905272,"y":-47.09603131140763,"lock":false,"visible":true,"heading":0,"__type":"end-point"}],"speedProfiles":[],"lookaheadKeyframes":[],"uid":"u6bgoKj1uG"}],"pc":{"speedLimit":{"minLimit":{"value":0,"label":"0"},"maxLimit":{"value":127,"label":"127"},"step":1,"from":20,"to":100},"bentRateApplicableRange":{"minLimit":{"value":0,"label":"0"},"maxLimit":{"value":1,"label":"1"},"step":0.001,"from":0,"to":0.1},"maxDecelerationRate":127},"name":"Path","uid":"LKeKndIfzz","lock":false,"visible":true}]}
  )");

  followPath(drawn, 2000);

  driveTo(-10, 1500, false);
  turnToPoint(-23.709, -23.462, 1, 1000);
  moveToPoint(-23.709, -23.462, 1, 2000, false, 6);
  turnToPoint(-23.709, -47.096, 1, 1000);
  moveToPoint(-23.709, -47.096, 1, 2000);
  driveTo(-16, 1000);
  turnToPoint(-47.152, -47.096, 1, 1000);
  moveToPoint(-47.152, -47.096, 1, 2000, false, 6);
  turnToPoint(-23.709, -47.096, 1, 1000);
  moveToPoint(-23.709, -47.096, 1, 2000);

  /*50 Point Autonomous Code From VEX Override Virtual Simulator:

  #include "vex.h"
  #include "motor-control.h"
  #include "path-following.h"
  using namespace vex;

  competition Competition;
  motor L1(PORT1, ratio6_1, false);
  motor L2(PORT2, ratio6_1, false);
  motor R1(PORT3, ratio6_1, true);
  motor R2(PORT4, ratio6_1, true);
  motor_group left_chassis(L1, L2);
  motor_group right_chassis(R1, R2);
  motor Lift(PORT5, ratio18_1, false);
  rotation LiftAngle(PORT6);
  motor Intake(PORT7, ratio18_1, false);
  motor Flipper(PORT8, ratio18_1, false);
  motor Toggler(PORT9, ratio18_1, false);
  inertial inertial_sensor(PORT10);
  rotation vertical_tracker(PORT11);
  distance front_sensor(PORT12);
  distance back_sensor(PORT13);
  distance left_sensor(PORT14);
  distance right_sensor(PORT15);
  digital_out Claw(Brain.ThreeWirePort.A);

  double distance_between_wheels = 10.5;
  double wheel_distance_in = (36.0 / 48.0) * 2.75 * M_PI;
  double distance_kp = 1.1, distance_ki = 0.1, distance_kd = 7;
  double turn_kp = 0.3, turn_ki = 0, turn_kd = 2.5;
  double heading_correction_kp = 0.6, heading_correction_ki = 0, heading_correction_kd = 4;
  bool using_horizontal_tracker = false;
  bool using_vertical_tracker = true;
  double vertical_tracker_dist_from_center = -0.47;
  double vertical_tracker_diameter = 2.125;

  void autonomous() {
    setPose(0, -62, 180);
    Toggler.spin(forward, 500, percent, true);
    wait(1000, msec);
    driveTo(-9, 1000);
    turnToAngle(90, 500);
    driveTo(-20, 500);
    Flipper.spin(forward, 100, percent);
    wait(500, msec);
    driveTo(10, 500);
    turnToPoint(-23.709, -23.462, -1, 300);
    driveTo(-22, 2000);
    wait(200, msec);
    Lift.spinToPosition(200, degrees, false);
    turnToPoint(-23.709, -47.096, -1, 500);
    driveTo(-12, 1500);
    Lift.spinToPosition(0, degrees, false);
    driveTo(10, 1500);
    turnToPoint(-47.152, -47.096, -1, 300);
    driveTo(-27, 1500);
    wait(200, msec);
    Lift.spinToPosition(300, degrees, false);
    turnToPoint(-23.709, -47.096, -1, 500);
    driveTo(-10, 1500);
    Lift.spinToPosition(0, degrees, false);
    wait(300, msec);
    driveTo(10, 1000);
    turnToPoint(-23.709, -65.824, -1, 500);
    driveTo(-23, 1500, true, 4);
    turnToAngle(10, 1000);
    wait(300, msec);
    turnToAngle(270, 1000);
    Lift.spinToPosition(400, degrees, false);
    wait(200, msec);
    turnToPoint(-23.709, -47.096, -1, 500);
    driveTo(-10, 500);
    Lift.spinToPosition(200, degrees, false);
    printf("x %.1f  y %.1f  heading %.0f\n", x_pos, y_pos, getInertialHeading());
  }

  void pre_auton() {
    inertial_sensor.calibrate();
    while (inertial_sensor.isCalibrating()) {
      wait(10, msec);
    }
    startOdometry();
  }

  int main() {
    Competition.autonomous(autonomous);
    pre_auton();
    while (true) {
      wait(100, msec);
    }
  }*/

}
