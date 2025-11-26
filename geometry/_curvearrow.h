#ifndef _CURVEARROW_H
#define _CURVEARROW_H

#include "EaTrivial_global.h"
#include "_vobject.h"

class EATRIVIAL_EXPORT _CurveArrow : public _Vobject
{
public:
    _CurveArrow();

    _CurveArrow(double scale, const MatrixXd& pts, std::vector<_Shape*>& children,
                double lnwidth, PnStyle lntype, color strokecolor, color fillcolor, int id);

    _CurveArrow* deep_clone() override;

    virtual void set_dash_offset(double offset) override;

    virtual void set_line_type(const PnStyle& styl) override;

    int get_num_curves() override {
        return 2;
    }

    MatrixXd get_nth_curve_points(int n) override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

};

#endif // _CURVEARROW_H
