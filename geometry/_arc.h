#ifndef _ARC_H
#define _ARC_H

#include "EaTrivial_global.h"
#include "_geometry.h"

class EATRIVIAL_EXPORT _Arc : public _Geometry
{
public:
    static const int num_components = 9;
    _Arc();
    // for sector related
    _Arc(double x, double y, double start_angle, double angle,
               double lnwidth, color strokecolor);
    _Arc(double x, double y, double r, double start_angle, double angle,
         double lnwidth, color strokecolor);
    _Arc(double x, double y, double start_angle, double angle,
         double lnwidth, color strokecolor, int id);
    _Arc(double x, double y, double r, double start_angle, double angle,
         double lnwidth, color strokecolor, int id);

    _Arc* deep_clone() override;

    void generate_points(const MatrixXd& ps) override;

    void on_draw(const Graphics2D &graph, double scale = 1.0) override;
    void set_anchors_and_handles(std::vector<Matrix<double, 3, 8> > vecMatrix);

protected:
    double _start_angle;
    double _angle;
    double _r;
};

#endif // _ARC_H
