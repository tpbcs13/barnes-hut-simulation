#ifndef SIM_H
#define SIM_H

#include <vector>
#include <memory>
#include "bhnode.h"

void addBody(double mass, double pos_x, double pos_y, double v_x, double v_y);
void initializeForces();
void step(double dt);
std::vector<std::pair<double, double>> createPositionsVec();
std::vector<std::pair<double, double>> createVelocitiesVec();

#endif