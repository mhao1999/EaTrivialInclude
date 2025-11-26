#ifndef _BEZIER_H
#define _BEZIER_H

#include "EaTrivial_global.h"
#include "_vobject.h"

class EATRIVIAL_EXPORT _Bezier : public _Vobject
{
public:
    _Bezier();

    /**
     * load svg file or svg icon
     */
    _Bezier(double scale, const MatrixXd& pts,
            bool hasstroke, bool hasfill, double lnwidth, PnStyle lntype,
            color strokecolor, color fillcolor);

    _Bezier(double scale, const MatrixXd& pts, double lnwidth, PnStyle lntype, color strokecolor, color fillcolor);

    _Bezier(double scale, const MatrixXd& pts, std::vector<_Shape*>& children,
            color strokecolor, bool isLine);

    _Bezier* deep_clone() override;

    void save_color() override;
    void restore_color() override;
    void interpolate_color(int idx, double alpha, double t) override;
    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

private:
    bool _hasstroke;
    bool _isLine;
};

#endif // _BEZIER_H
