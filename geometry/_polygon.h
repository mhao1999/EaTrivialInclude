#ifndef _POLYGON_H
#define _POLYGON_H

#include "EaTrivial_global.h"
#include "_geometry.h"

class EATRIVIAL_EXPORT _Polygon : public _Geometry
{
public:
    _Polygon();

    _Polygon(const MatrixXd& pts, double lnwidth, PnStyle lnType,
             color strokecolor, color fillcolor);
    _Polygon(const MatrixXd& pts, double lnwidth, PnStyle lnType,
             color strokecolor, color fillcolor, int id);

    void init(const MatrixXd& pts, double lnwidth, PnStyle lnType,
              color strokecolor, color fillcolor);

    _Polygon* deep_clone() override;

    // self.set_anchors_and_handles(*[
    // interpolate(points[:-1], points[1:], a)
    // for a in np.linspace(0, 1, npcc)])
    // 设置bezier曲线的锚点和控制点
    void set_anchors_and_handles(std::vector<Matrix<double, 3, Dynamic>> vecMatrix);

    void generate_points(const MatrixXd& ps) override;

    /**
     * @brief on_draw绘制到QImage上面
     * 生成动画
     * @param graph
     */
    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

private:
    int strd; // stride
};

#endif // _POLYGON_H
