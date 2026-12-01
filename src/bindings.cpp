#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include "sim.h"

namespace py = pybind11;
using namespace pybind11::literals;

PYBIND11_MODULE(barneshut, m) {
    m.doc() = "Barnes-Hut n-body simulator functions.";

    m.def("add_body", &addBody, "Add a new body.", "mass"_a, "pos_x"_a, "pos_y"_a, "v_x"_a, "v_y"_a);

    m.def("initialize_forces", &initializeForces, "Initialize forces for all bodies in the system.");

    m.def("step", &step, "dt"_a);

    m.def("get_positions", []() {
        std::vector<std::pair<double, double>> positionsVec = createPositionsVec();
        const int n = positionsVec.size();
        py::array_t<double> positions = py::array_t<double>({n, 2});
        auto r = positions.mutable_unchecked();
        
        for (py::ssize_t i = 0; i < n; ++i) {
            r(i, 0) = positionsVec[i].first;
            r(i, 1) = positionsVec[i].second;
        }

        return positions;
    });

    m.def("get_velocities", []() {
        std::vector<std::pair<double, double>> velocitiesVec = createVelocitiesVec();
        const int n = velocitiesVec.size();
        py::array_t<double> velocities = py::array_t<double>({n, 2});
        auto v = velocities.mutable_unchecked();
        
        for (py::ssize_t i = 0; i < n; ++i) {
            v(i, 0) = velocitiesVec[i].first;
            v(i, 1) = velocitiesVec[i].second;
        }

        return velocities;
    });
}