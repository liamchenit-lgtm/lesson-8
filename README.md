[![Open in Visual Studio Code](https://classroom.github.com/assets/open-in-vscode-2e0aaae1b6195c2367325f4f02e2d04e9abb55f0b24a779b69b11b9e10269abc.svg)](https://classroom.github.com/online_ide?assignment_repo_id=24086896&assignment_repo_type=AssignmentRepo)


# Lesson 8 · Navigate with LemLib

**Goal:** Predict where the robot will go, run a route, then compare your prediction with the V5 Brain's position estimate.

## First run

1. Open the lesson folder in VS Code with PROS. This project already includes LemLib 0.5.5.
2. Check [globals.cpp](src/globals.cpp) against your robot. The local Lesson 5 copy uses left motor 20 and right motor 10 (reversed), with arm 9 and claw 15. The Lesson 8 IMU connects to port 11. The drivetrain assumes green motors, 4-inch wheels, an 11.75-inch track width and 200 RPM at the wheels.
3. Build and upload using PROS. Place the robot on a marked starting spot with room to turn. Keep it still during calibration.
4. On the Brain, tap **Match → Red → Red Auton 1**. Stay on the detail screen. Selecting a route only prepares it. Going back clears that selection.
5. Use your classroom competition switch or controller competition mode to start autonomous. Watch the first turn aim for 90°. The next command faces a point behind the starting spot. Does the robot drive there?
6. Disable the robot before moving it back to the start. In Driver mode, use the left stick up/down to drive and the right stick left/right to steer. Without field control, the program starts in Driver after calibration. Selecting a route does not start it. The route screen shows Driver, Disabled or Auto.

## Read the field

Imagine looking down at the robot. Each sample route starts with `chassis.setPose(0, 0, 0)`. This sets the estimated starting position and direction without moving the robot. The axes stay fixed as the robot turns.

```text
                       +Y  (0°)
                        ↑
   (-20, 20)  ●         │         ● (20, 20)
                        │
  -X (270°)  ←──────────▲──────────→ +X (90°)
                     (0, 0)
                        ↓
                       -Y (180°)
```

X and Y are in inches. Heading increases clockwise. A heading of 360° faces the same direction as 0°. The detail screen updates about ten times per second using motor encoders and the IMU. Wheel slip can make the estimate differ from the actual location.

## Predict, run, measure

Open [Autonomous_Paths.cpp](src/Autonomous_Paths.cpp). Under **Match**, choose a color and route. Leave the detail screen open to see X, Y and heading.

| Route | What to watch |
| --- | --- |
| Red Auton 1 | How much do X and Y change during an in-place turn? |
| Red Auton 2 | Which side stays still during each swing? |
| Blue Auton 1 | Mark both dots and the origin on the floor. Predict the order of the stops. |
| Blue Auton 2 | Compare the heading at the first dot with Blue Auton 1. |

For **Blue Auton 1**, clear the entire triangle shown by the two dots and the origin, allowing extra room for the robot to turn. Pause your observations at each stop and record the readings.

| Stop | Predicted (X, Y) | Brain (X, Y) | Measured on floor (X, Y) |
| --- | --- | --- | --- |
| 1 | | | |
| 2 | | | |
| 3 | | | |

Change only the first X target from 20 to 10. Sketch the new path, rebuild, upload and repeat. Explain why the second target stays in the same place.

**Challenge:** Write your own route in `exampleAuton()`. Select **Skills → Auton** to test it. This route starts empty.

**Troubleshooting:** If nothing moves, check that a route detail screen is open and autonomous is enabled. If the robot turns when it should drive straight, check motor directions. If heading drifts while stationary, restart with the robot still and check the IMU connection.

## File organization

Headers in `include/` declare the interfaces. Their matching `.cpp` files in
`src/` contain the implementations and are compiled separately by the Makefile.

- `globals.hpp` / `globals.cpp`: shared hardware and LemLib configuration.
  Change ports, geometry and tuning values in `globals.cpp`. Headers use `extern`
  so every source file refers to the same objects.
- `Autonomous_Paths.hpp` / `Autonomous_Paths.cpp`: route declarations / route bodies.
- `AutonSelector.hpp` / `AutonSelector.cpp`: selector types and interfaces / screen
  drawing, touch handling and route dispatch.
- `sensor_loc.hpp` / `sensor_loc.cpp`: distance-sensor correction interface / implementation.
- `main.cpp`: PROS callbacks and route registration.

Include headers, never `.cpp` files. Put new ordinary function definitions in
one `.cpp`; keep default argument values on the header declaration only.
