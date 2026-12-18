[![Open in Visual Studio Code](https://classroom.github.com/assets/open-in-vscode-2e0aaae1b6195c2367325f4f02e2d04e9abb55f0b24a779b69b11b9e10269abc.svg)](https://classroom.github.com/online_ide?assignment_repo_id=24086896&assignment_repo_type=AssignmentRepo)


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
