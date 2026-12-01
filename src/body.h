#ifndef BODY_H
#define BODY_H

struct Body {
public:
    Body(double mass, double pos_x, double pos_y, double v_x, double v_y);

    const double mass;
    double pos_x;
    double pos_y;
    double v_x;
    double v_y;
    double f_x = 0.0;
    double f_y = 0.0;

    void kick(double dt);
    void drift(double dt);
    void resetForce();
};

#endif
