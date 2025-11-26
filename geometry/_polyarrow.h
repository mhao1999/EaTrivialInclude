#ifndef _POLYARROW_H
#define _POLYARROW_H

#include "EaTrivial_global.h"
#include "_polygon.h"

class EATRIVIAL_EXPORT _PolyArrow : public _Polygon
{
public:
    _PolyArrow();
    _PolyArrow(const MatrixXd& pts, std::vector<_Shape*>& children,
               double lnwidth, PnStyle lnType, color strokecolor, color fillcolor, int id);

    _PolyArrow* deep_clone() override;

    virtual void set_dash_offset(double offset) override;

    virtual void set_line_type(const PnStyle& styl) override;

    int get_num_curves() override;

    MatrixXd get_nth_curve_points(int n) override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;
};

#endif // _POLYARROW_H
