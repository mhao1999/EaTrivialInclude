#ifndef _CHANGECLRANIM_H
#define _CHANGECLRANIM_H

#include "EaTrivial_global.h"
#include "_anim.h"

typedef Eigen::Matrix<double, 4, 1, Eigen::DontAlign> MatrixColor;
class EATRIVIAL_EXPORT _ChangeClrAnim : public _Anim
{
public:
    inline static const MatrixColor red_color =
        (MatrixColor() << 255, 255, 0, 0).finished();
    inline static const MatrixColor green_color =
        (MatrixColor() << 255, 0, 255, 0).finished();
    inline static const MatrixColor blue_color =
        (MatrixColor() << 255, 0, 0, 255).finished();

    _ChangeClrAnim(_Shape* obj, double offset, double run_time);

    virtual ~_ChangeClrAnim() {}

    _Shape* create_target() override {
        return this->mobject;
    }

    virtual void draw(const Graphics2D& ctx) override;

    void interpolate(int idx, double alpha, double t) override;

    // void interpolate_mobject(double alpha) override;
};

#endif // _CHANGECLRANIM_H
