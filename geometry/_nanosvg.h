#ifndef _NANOSVG_H
#define _NANOSVG_H

#include "EaTrivial_global.h"
#include "_vobject.h"

/**
 * @brief The _NanoSvg class
 * include multiple _Bezier curve as children
 */
class EATRIVIAL_EXPORT _NanoSvg : public _Vobject
{
public:
    _NanoSvg();
    _NanoSvg(const MatrixXd& pts, double minx, double miny,
             double scale, NSVGimage* image, double lnwidth,
             color strokecolor, color fillcolor, bool hasbg, color bgcolor, int id);

    _NanoSvg* deep_clone() override;

    Vector3d get_critical_point(const Vector3d& direction) override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

    void save_color() override;
    void restore_color() override;

    void interpolate_color(int idx, double alpha, double t) override;

private:
    double _minx;
    double _miny;
    bool _hasbg;
    color _bgcolor;
};

#endif // _NANOSVG_H
