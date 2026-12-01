# Barnes-Hut N-body Simulator

A 2D N-body gravitational simulation using the Barnes-Hut algorithm with a physics API written in C++ and exposed to Python via Pybind11.

## Prerequisites
### To compile the C++ module
- A C++ 17 compiler
- CMake 3.18+

### To run the simulation in Python
- Python 3.9+ (tested on Python 3.14)
- NumPy
- SciPy
- Matplotlib

To install the required Python packages via pip:
```bash
pip install numpy scipy matplotlib
```

## Build and Run
### Build
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Run
```bash
python python/main.py
```

## The Barnes-Hut Algorithm
The Barnes-Hut algorithm uses force approximation in order to reduce the time complexity of running an N-body simulation from O(N²) to O(N log N), allowing for the efficient simulation of thousands of particles. A quadtree is used to recursively divide the simulation space into quadrants. Forces from particles in nearby quadrants are computed directly, while forces from sufficiently distant quadrants are approximated using their center of mass. To determine whether a quadrant is sufficiently distant, the ratio s/d, with s being the width of the quadrant and d being the distance to the quadrant's center of mass, is computed and compared with the parameter θ. Should s/d fall below θ, force computation is performed using the quadrant's center of mass instead of the individual particles.

## Simulation Scenario
This simulation demonstrates the collision of two N = 4000 clusters. Particle positions and velocities are initialized randomly following a two-dimensional approximation of a Plummer sphere. The simulation is unitless and uses a timestep of dt = 0.005, threshold θ = 0.5, and softening ε = 0.05.

### Animation
The following animation produced after running the simulation shows the collision and merger of two N = 4000 clusters, up to simulation time 22.5.


https://github.com/user-attachments/assets/a66f7c60-dc38-41c0-8677-3be78954cbbb

