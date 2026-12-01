#include <vector>
#include <memory>
#include "sim.h"
#include "body.h"
#include "bhnode.h"

std::vector<Body> bodies;
static std::unique_ptr<BHNode> buildTree();

void addBody(double mass, double pos_x, double pos_y, double v_x, double v_y)
{
    bodies.push_back(Body(mass, pos_x, pos_y, v_x, v_y));
}

void initializeForces()
{
    auto root = buildTree();
    for (Body& b : bodies)
        root->calcNetForce(&b);
}

void step(double dt)
{
    for(Body &b : bodies)
        b.kick(dt);

    for(Body &b : bodies)
        b.drift(dt);

    auto root = buildTree();
    for (Body& b : bodies)
        root->calcNetForce(&b);

    for(Body&b : bodies) {
        b.kick(dt);
        b.resetForce();
    }
}

std::vector<std::pair<double, double>> createPositionsVec()
{
    std::vector<std::pair<double, double>> positionsVec;
    for (const Body& b : bodies)
        positionsVec.push_back(std::pair<double, double>(b.pos_x, b.pos_y));
    return positionsVec;
}

std::vector<std::pair<double, double>> createVelocitiesVec()
{
    std::vector<std::pair<double, double>> velocitiesVec;
    for (const Body& b : bodies)
        velocitiesVec.push_back(std::pair<double, double>(b.v_x, b.v_y));
    return velocitiesVec;
}

static std::unique_ptr<BHNode> buildTree()
{
    double min_x = bodies[0].pos_x;
    double max_x = bodies[0].pos_x;
    double min_y = bodies[0].pos_y;
    double max_y = bodies[0].pos_y;
    for (const Body& b : bodies) {
        min_x = std::min(min_x, b.pos_x);
        max_x = std::max(max_x, b.pos_x);
        min_y = std::min(min_y, b.pos_y);
        max_y = std::max(max_y, b.pos_y);
    }

    double rootHalfLength = std::max(max_x - min_x, max_y - min_y) / 2;
    double rootCenter_x = (min_x + max_x) / 2;
    double rootCenter_y = (min_y + max_y) / 2;

    auto root = std::make_unique<BHNode>(rootHalfLength, rootCenter_x, rootCenter_y);

    for (Body& b : bodies)
        root->insert(&b);

    return root;
}