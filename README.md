# CirSim: Circle Simulation

This simulation is of a particle that is moving around
the outside of a circle under the influence of a magnetic
Lorentz force, where the particle pushes on a central disk
that can be locked into place as the particle moves along
the edge of the circle.

[GIF Animation](docs/Animation.md)

![Positions Screenshot](docs/positions.png)

## Dependencies

The simulation will be easiest to run on Linux, having
dependencies on the following libraries:

- `gmpxx`: GMP (numerical multiple precision)
- `gtkmm-3.0`: GTK 3.0 (graphical interface)

## Compiling

The simulation was developed in CLion. But it should be
possible to compile using the usual CMake workflow.

## Running

Graphical interface:

`$ ./cmake-build-release/src/window/cirsim_window cfg/config2.txt`
