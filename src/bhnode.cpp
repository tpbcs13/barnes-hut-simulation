#include <cmath>
#include <memory>
#include "body.h"
#include "bhnode.h"

constexpr double G = 1.0;
constexpr double theta = 0.5;
constexpr double epsilon = 0.05; 
constexpr double min_cell_size = 1e-6;

BHNode::BHNode(double halfLength, double center_x, double center_y,
    Body* body) : halfLength(halfLength), center_x(center_x),
    center_y(center_y), body(body) {}

void BHNode::subdivide()
{
    if (body->pos_x >= center_x && body->pos_y >= center_y) {
        double childCenter_x = center_x + halfLength / 2;
        double childCenter_y = center_y + halfLength / 2;
        NE = std::make_unique<BHNode>(halfLength / 2, childCenter_x, childCenter_y);
        NE->insert(body);
    }
    else if (body->pos_x < center_x && body->pos_y >= center_y) {
        double childCenter_x = center_x - halfLength / 2;
        double childCenter_y = center_y + halfLength / 2;
        NW = std::make_unique<BHNode>(halfLength / 2, childCenter_x, childCenter_y);
        NW->insert(body);
    }
    else if (body->pos_x >= center_x && body->pos_y < center_y) {
        double childCenter_x = center_x + halfLength / 2;
        double childCenter_y = center_y - halfLength / 2;
        SE = std::make_unique<BHNode>(halfLength / 2, childCenter_x, childCenter_y);
        SE->insert(body);
    }
    else {
        double childCenter_x = center_x - halfLength / 2;
        double childCenter_y = center_y - halfLength / 2;
        SW = std::make_unique<BHNode>(halfLength / 2, childCenter_x, childCenter_y);
        SW->insert(body);
    }

    body = nullptr;
}

void BHNode::insert(Body* b)
{
    bool leaf = (NE == nullptr && NW == nullptr && SE == nullptr && SW == nullptr);

    if (leaf && body == nullptr) {
        body = b;
        totalMass = b->mass;
        com_x = b->pos_x;
        com_y = b->pos_y;
        return;
    }

    if (leaf && body != nullptr && (halfLength < min_cell_size || (b->pos_x == body->pos_x && b->pos_y == body->pos_y))) {
        totalMass += b->mass;
        com_x = (com_x * (totalMass - b->mass) + b->mass * b->pos_x) / totalMass;
        com_y = (com_y * (totalMass - b->mass) + b->mass * b->pos_y) / totalMass;
        return;
    }
    else {
        if (leaf)
            subdivide();

        if (b->pos_x >= center_x && b->pos_y >= center_y) {
            if (NE)
                NE->insert(b);
            else {
                double childCenter_x = center_x + halfLength / 2;
                double childCenter_y = center_y + halfLength / 2;
                NE = std::make_unique<BHNode>(halfLength / 2, childCenter_x, childCenter_y);
                NE->insert(b);
            }
        }
        else if (b->pos_x < center_x && b->pos_y >= center_y) {
            if (NW)
                NW->insert(b);
            else {
                double childCenter_x = center_x - halfLength / 2;
                double childCenter_y = center_y + halfLength / 2;
                NW = std::make_unique<BHNode>(halfLength / 2, childCenter_x, childCenter_y);
                NW->insert(b);
            }
        }
        else if (b->pos_x >= center_x && b->pos_y < center_y) {
            if (SE)
                SE->insert(b);
            else {
                double childCenter_x = center_x + halfLength / 2;
                double childCenter_y = center_y - halfLength / 2;
                SE = std::make_unique<BHNode>(halfLength / 2, childCenter_x, childCenter_y);
                SE->insert(b);
            }
        }
        else {
            if (SW)
                SW->insert(b);
            else {
                double childCenter_x = center_x - halfLength / 2;
                double childCenter_y = center_y - halfLength / 2;
                SW = std::make_unique<BHNode>(halfLength / 2, childCenter_x, childCenter_y);
                SW->insert(b);
            }
        }

        double prevTotalMass = totalMass;
        totalMass += b->mass;
        com_x = (prevTotalMass * com_x + b->mass * b->pos_x) / totalMass;
        com_y = (prevTotalMass * com_y + b->mass * b->pos_y) / totalMass;
    }
}

void BHNode::calcNetForce(Body* target) const
{
    bool leaf = (NE == nullptr && NW == nullptr && SE == nullptr && SW == nullptr);

    if (leaf) {
        if (body == nullptr || body == target)
            return;

        double d_x = body->pos_x - target->pos_x;
        double d_y = body->pos_y - target->pos_y;
        double dist_sq = d_x * d_x + d_y * d_y + epsilon * epsilon;
        double inv_dist3 = 1.0 / (dist_sq * std::sqrt(dist_sq));

        double coeff = G * target->mass * body->mass * inv_dist3;
        target->f_x += coeff * d_x;
        target->f_y += coeff * d_y;
    }
    else {
        double s = halfLength * 2;
        double d_x = com_x - target->pos_x;
        double d_y = com_y - target->pos_y;
        double dist_sq = d_x * d_x + d_y * d_y;

        if (s * s < theta * theta * dist_sq) {
            double soft_dist_sq = dist_sq + epsilon * epsilon;
            double inv_dist3 = 1.0 / (soft_dist_sq * std::sqrt(soft_dist_sq));

            double coeff = G * target->mass * totalMass * inv_dist3;
            target->f_x += coeff * d_x;
            target->f_y += coeff * d_y;
        }
        else {
            if (NE) NE->calcNetForce(target);
            if (NW) NW->calcNetForce(target);
            if (SE) SE->calcNetForce(target);
            if (SW) SW->calcNetForce(target);
        }
    }
}