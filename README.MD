# DroneSim

### A Custom Physics-Based Drone and Robotics Simulator

DroneSim is a custom-built physics-based simulation environment developed in C++20. The project aims to simulate the physical behaviour of drones and robotic systems by implementing the underlying physics, mathematical models, and control systems from scratch.

The primary objective is to build a modular and extensible simulator capable of modelling rigid-body motion, rotational dynamics, motor behaviour, flight controllers, sensors, and robotic systems.

Rather than relying on an existing complete simulation engine, DroneSim focuses on developing the core simulation architecture and physics calculations independently.

---

## Project Objectives

The long-term objectives of DroneSim include:

- Implementing accurate rigid-body physics and motion dynamics.
- Simulating rotational motion, torque, and inertia.
- Modelling electric motors and propeller behaviour.
- Developing a physics-based multirotor drone simulation.
- Implementing flight-control algorithms and PID controllers.
- Simulating onboard sensors such as IMUs, GPS, barometers, and magnetometers.
- Developing a 3D visualization environment.
- Supporting environmental effects such as wind and collisions.
- Extending the simulation framework to support other robotic systems, including quadruped robots.

## Technology Stack

| Component | Technology |
|---|---|
| Programming Language | C++20 |
| Build System | CMake |
| Package Manager | vcpkg |
| Mathematics Library | GLM |
| Compiler | Microsoft Visual C++ (MSVC) |
| Development Environment | Visual Studio Code |
| Platform | Windows 11 |
| Rendering (planned) | OpenGL and GLFW |
| 3D Model Loading (planned) | Assimp |
| User Interface (planned) | Dear ImGui |

---

## Project Architecture

The project follows a modular structure, separating physics calculations, simulation management, and application entry points.

```text
DroneSim/
│
├── .vscode/
│
├── include/
│   └── physics/
│       ├── RigidBody.h
│       └── PhysicsWorld.h
│
├── src/
│   ├── main.cpp
│   │
│   └── physics/
│       ├── RigidBody.cpp
│       └── PhysicsWorld.cpp
│
├── build/
│
├── CMakeLists.txt
├── vcpkg.json
└── README.md
```

### Core Components

**RigidBody**

Responsible for representing a physical body and calculating its translational motion.

Its current responsibilities include:

- Mass and inverse mass management.
- Position, velocity, and acceleration.
- Accumulation of external forces.
- Persistent force management.
- Gravity application.
- Numerical integration.
- Static body handling.

**PhysicsWorld**

Responsible for managing the simulation and updating registered rigid bodies.

Its current responsibilities include:

- Registering rigid bodies.
- Preventing duplicate body registration.
- Applying gravitational acceleration.
- Managing the simulation timestep.
- Running fixed-timestep physics updates.
- Limiting the number of simulation substeps.
- Clearing temporary forces after each physics update.

---

## Implemented Physics

### 1. Rigid Body Translational Dynamics

The simulator currently implements Newton's second law of motion:

\[
\vec{F}_{net}=m\vec{a}
\]

Therefore, acceleration is calculated as:

\[
\vec{a}=\frac{\vec{F}_{net}}{m}
\]

The implementation uses inverse mass to simplify the calculation:

\[
m^{-1}=\frac{1}{m}
\]

\[
\vec{a}=\vec{F}_{net}\cdot m^{-1}
\]

The rigid body maintains the following physical properties:

- Mass
- Inverse mass
- Position
- Velocity
- Acceleration
- Accumulated force
- Persistent force

All physics calculations use double-precision floating-point values.

### 2. Gravity

Gravity is implemented as an external force acting on a rigid body.

\[
\vec{F}_{gravity}=m\vec{g}
\]

The simulator currently uses a right-handed coordinate system with the Z-axis pointing upward.

The default gravitational acceleration is:

\[
\vec{g}=(0,0,-9.81)\ m/s^2
\]

This means objects accelerate in the negative Z direction when gravity is applied.

### 3. Force Management

The simulator supports two categories of external forces.

**Temporary forces**

These forces are applied during a simulation update and cleared after the integration step.

Examples include:

- A short-duration external push.
- An impact force.
- A one-time applied force.

**Persistent forces**

These forces remain active across simulation updates until explicitly removed or cleared.

Examples include:

- Continuous thrust.
- Constant external loading.
- Sustained forces acting on a rigid body.

This separation allows the simulator to represent both instantaneous and continuous physical interactions.

### 4. Numerical Integration

The simulator currently uses the semi-implicit Euler integration method.

Acceleration is calculated first:

\[
\vec{a}_t=\frac{\vec{F}_{net}}{m}
\]

Velocity is updated:

\[
\vec{v}_{t+\Delta t}=\vec{v}_t+\vec{a}_t\Delta t
\]

Position is then updated using the new velocity:

\[
\vec{x}_{t+\Delta t}=\vec{x}_t+\vec{v}_{t+\Delta t}\Delta t
\]

Semi-implicit Euler is used because it provides better stability for many physical simulation problems than explicit Euler while remaining computationally inexpensive.

### 5. Fixed Timestep Simulation

The PhysicsWorld class uses a fixed-timestep accumulator to ensure consistent physics calculations independent of the application's rendering or update frequency.

Current simulation settings:

| Parameter | Value |
|---|---:|
| Fixed timestep | 0.002 seconds |
| Physics update frequency | 500 Hz |
| Maximum substeps per update | 10 |
| Maximum simulated time per update | 0.02 seconds |

The accumulator stores elapsed frame time and executes physics updates whenever enough time has accumulated for a complete physics step.

A maximum substep limit prevents excessive catch-up calculations during unusually long application frames.

When the maximum number of substeps is reached, overdue whole simulation steps are discarded while retaining the fractional remainder. This prevents an unbounded accumulation of simulation work, although simulation time can fall behind real time during large stalls.

---

## Build Instructions

### Prerequisites

Before building DroneSim, ensure the following tools are installed:

- Windows 11
- Visual Studio Build Tools with MSVC C++ compiler
- CMake
- vcpkg
- Visual Studio Code (recommended)

### Dependencies

The currently implemented physics system uses GLM for vector mathematics.

GLM is managed through vcpkg.

### Building the Project

Open the MSVC x64 Native Tools Command Prompt and navigate to the project directory.

```bash
cd C:\Projects\DroneSim
```

Configure the project:

```bash
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_TOOLCHAIN_FILE="C:/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/VC/vcpkg/scripts/buildsystems/vcpkg.cmake"
```

Build the project:

```bash
cmake --build build
```

Run the executable:

```bash
.\build\DroneSim.exe
```

The project can also be built using the included `build_debug.bat` script from an appropriate terminal.

---

## Physics Validation and Testing

The current rigid-body physics implementation has been tested against expected mathematical results.

| Test | Description | Result |
|---|---|---|
| Constant force | Verified acceleration, velocity, and position under constant force. | Passed |
| Free fall | Compared simulated motion against gravitational equations. | Passed |
| Static body | Verified that a zero-mass body does not move under applied forces. | Passed |
| Constant velocity | Verified motion without external forces. | Passed |
| Frame-rate consistency | Compared results at 30, 60, and 120 updates per second. | Passed |
| Multiple rigid bodies | Verified independent simulation of multiple bodies. | Passed |
| Persistent force | Verified continuous force application. | Passed |
| Persistent force removal | Verified that a body continues moving after a force is removed. | Passed |
| Maximum substep limit | Verified protection against excessive catch-up calculations. | Passed |
| Duplicate registration | Verified that a rigid body is not updated multiple times due to duplicate registration. | Passed |
| Clean build | Reconfigured and rebuilt the project from a clean build directory. | Passed |

### Free-Fall Validation Example

A 1 kg rigid body was placed at an initial height of 10 metres with zero initial velocity.

Simulation parameters:

- Mass: 1 kg
- Initial position: (0, 0, 10)
- Initial velocity: (0, 0, 0)
- Gravitational acceleration: -9.81 m/s²
- Simulation duration: 1 second
- Timestep: 0.002 seconds

Expected velocity after one second:

\[
v=-9.81\ m/s
\]

Expected position using semi-implicit Euler:

\[
z=5.08519\ m
\]

The simulator produced the expected numerical results.

---

## Planned Improvements and Future Development

The following capabilities are planned to expand DroneSim into a more complete drone and robotics simulation environment.

### Rotational Rigid Body Dynamics

Extend the existing rigid-body model to support rotational motion.

Planned capabilities:

- Angular velocity and angular acceleration.
- Torque accumulation and application.
- Inertia tensors and inverse inertia tensors.
- Quaternion-based orientation representation.
- Angular integration.
- Gyroscopic effects and full rigid-body rotational dynamics.

### Motor and Propeller Simulation

Develop mathematical models to simulate electric motors and propellers.

Planned capabilities:

- Motor speed and angular velocity.
- Motor torque and thrust generation.
- Propeller thrust and aerodynamic drag.
- Motor response time and acceleration limits.
- Voltage and power-related motor behaviour.
- Configurable motor and propeller parameters.

### Multirotor Drone Physics

Build a complete multirotor physics model using the existing rigid-body framework.

Planned capabilities:

- Quadcopter frame configuration.
- Individual motor placement and orientation.
- Thrust and torque calculations.
- Motor mixing and control allocation.
- Centre of mass and inertia calculations.
- Translational and rotational flight dynamics.

### Flight Controller Simulation

Implement a software-based flight controller capable of controlling the simulated drone.

Planned capabilities:

- PID controllers.
- Attitude and angular-rate control.
- Altitude and position control.
- Motor output allocation.
- Flight modes.
- Controller tuning and performance analysis.

### Sensor Simulation

Develop virtual sensors to reproduce the behaviour of commonly used drone hardware.

Planned sensors:

- IMU (accelerometer and gyroscope).
- GPS receiver.
- Barometer.
- Magnetometer.
- Sensor noise and measurement inaccuracies.
- Sensor update frequencies and sampling behaviour.

### 3D Visualization Environment

Develop a graphical environment to visualize the simulation.

Planned capabilities:

- OpenGL-based rendering.
- GLFW window and input management.
- 3D camera controls.
- Drone and robotic model visualization.
- Assimp-based 3D model loading.
- Real-time position and orientation visualization.
- Dear ImGui-based simulation controls and telemetry panels.

### Environmental Physics

Extend the simulator to account for external environmental interactions.

Planned capabilities:

- Wind and air resistance.
- Aerodynamic drag.
- Collision detection.
- Collision response.
- Ground interaction.
- Configurable simulation environments.

### Robotics Support

Extend the underlying physics architecture beyond multirotor drones.

Potential capabilities:

- Robotic leg dynamics.
- Joint and actuator modelling.
- Quadruped robot simulation.
- Inverse kinematics.
- Joint constraints.
- Walking and locomotion control.

---

## Engineering Principles

DroneSim is being developed around the following principles:

1. **Built from scratch:** Core physics and simulation behaviour are implemented independently rather than delegated to an existing complete simulation engine.
2. **Modular architecture:** Physics, motors, controllers, sensors, and rendering should remain separate components.
3. **Mathematical correctness:** Physical behaviour should be derived from established equations and validated through numerical tests.
4. **Extensibility:** New drone configurations and robotic systems should be supported without restructuring the entire codebase.
5. **Performance:** Simulation calculations should be efficient enough to support real-time operation.
6. **Maintainability:** Clear interfaces, consistent naming, and proper documentation should make the project easier to understand and extend.

---

## Project Status

The current implementation includes a working C++20 build environment, a rigid-body translational physics model, and a fixed-timestep physics world.

The foundational physics implementation has passed the listed validation tests and has been successfully rebuilt from a clean build directory.

Further development will focus on rotational dynamics, actuator modelling, multirotor physics, flight control, sensor simulation, and graphical visualization.

---

## License

License information will be added when the project license is selected.