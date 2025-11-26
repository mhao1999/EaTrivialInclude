#ifndef _RECTANGLE_H
#define _RECTANGLE_H

#include "EaTrivial_global.h"
#include "_geometry.h"

class EATRIVIAL_EXPORT _Rectangle : public _Geometry
{
public:
    _Rectangle();
    _Rectangle(const MatrixXd& pts, double lnwidth,
               color strokecolor, color fillcolor, int id);
    _Rectangle(const _Rectangle& rec);

    _Rectangle* deep_clone() override;

    // self.set_anchors_and_handles(*[
    // interpolate(points[:-1], points[1:], a)
    // for a in np.linspace(0, 1, npcc)])
    // 设置bezier曲线的锚点和控制点
    void set_anchors_and_handles(std::vector<Matrix<double, 3, 4> > vecMatrix);

    void generate_points(const MatrixXd& ps) override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;
};

#endif // _RECTANGLE_H
