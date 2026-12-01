#include "body.h"

Body::Body(double mass, double pos_x, double pos_y, double v_x, double v_y)
    : mass(mass), pos_x(pos_x), pos_y(pos_y), v_x(v_x), v_y(v_y) {}

void Body::kick(double dt)
{
    v_x += f_x / mass * 0.5 * dt;
    v_y += f_y / mass * 0.5 * dt;
}

void Body::drift(double dt)
{
    pos_x += v_x * dt;
    pos_y += v_y * dt;
}

void Body::resetForce()
{
    f_x = f_y = 0.0;
}