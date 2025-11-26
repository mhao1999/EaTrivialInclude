#ifndef _TEX_H
#define _TEX_H

#include "EaTrivial_global.h"
#include "_glyph.h"
#include "geometry/eabbox.h"

class EATRIVIAL_EXPORT _Tex : public _Vobject
{
public:
    _Tex();

    /**
     * @brief _Tex
     * @param fontSize
     * @param scale 原来eadrawingarea绘制时公式相关的尺寸都放大了
     * 这里要相应的缩小
     * @param boxes
     * @param strokecolor
     */
    _Tex(const MatrixXd& pts, double x, double y, EaBBox& bx,
         EaBBox& transbx, int fontSize,
         double angle, double scale, const TxtStyle& ts,
         std::vector<_Glyph*>& boxes,
         color strokecolor, color fillcolor, int id);

    _Tex* deep_clone() override;

    bool has_no_points() override { return true; }

    Vector3d get_critical_point(const Vector3d& direction) override;

    void generate_points(const MatrixXd& ps) override;

    void shift(const Vector3d& v3d) override;

    double scaleForWH();

    void save() override;

    void restore() override;

    /**
     * @brief on_draw绘制到QImage上面
     * 生成动画
     * @param graph
     */
    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

    void ondraw_with_bbox(const Graphics2D& graph, double scale = 1.0) override;

private:

//    std::vector<_Shape*> _glyphs;
    EaBBox _bx;

    EaBBox _transbx;

    TxtStyle _ts = TxtStyle::TS_NONE;

    int _fontSize;
};

#endif // _TEX_H
