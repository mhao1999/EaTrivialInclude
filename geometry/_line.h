#ifndef _LINE_H
#define _LINE_H

#include "EaTrivial_global.h"
#include "_geometry.h"

class EATRIVIAL_EXPORT _Line : public _Geometry
{
public:
    _Line();
    _Line(const MatrixXd& pts, double lnwidth, PnStyle lntype,
          color strokecolor, color fillcolor);
    _Line(const MatrixXd& pts, double lnwidth, PnStyle lntype,
               color strokecolor, color fillcolor, int id);
    _Line(const _Line& rec);

    _Line* deep_clone() override;
    void init(const MatrixXd& pts, double lnwidth, PnStyle lntype,
                     color strokecolor, color fillcolor);
    void generate_points(const MatrixXd& ps) override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;
};

class EATRIVIAL_EXPORT _Arrow : public _Line
{
public:
    _Arrow();
    _Arrow(const MatrixXd& pts, std::vector<_Shape*>& children, double lnwidth,
          color strokecolor, color fillcolor, int id);
    _Arrow(const _Arrow& rec);

    _Arrow* deep_clone() override;

    int get_num_curves() override { return 1; }

    MatrixXd get_nth_curve_points(int n) override;

    // void generate_points(const MatrixXd& ps) override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;
};

#endif // _LINE_H
