#ifndef BHNODE_H
#define BHNODE_H

#include <memory>
#include "body.h"

struct BHNode {
    BHNode(double halfLength, double center_x, double center_y,
        Body* body = nullptr);
        
    double halfLength = 0.0;
    double center_x = 0.0;
    double center_y = 0.0;
    double totalMass = 0.0;
    double com_x = 0.0;
    double com_y = 0.0;
    Body* body;
    std::unique_ptr<BHNode> NE;
    std::unique_ptr<BHNode> NW;
    std::unique_ptr<BHNode> SE;
    std::unique_ptr<BHNode> SW;

    void subdivide();
    void insert(Body*);
    void calcNetForce(Body*) const;
};

#endif