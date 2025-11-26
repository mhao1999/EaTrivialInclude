#ifndef _SWAPPOS_H
#define _SWAPPOS_H

#include "EaTrivial_global.h"
#include "_anim.h"

class EATRIVIAL_EXPORT _SwapPos : public _Anim
{
public:
    _SwapPos(_Shape* first, const Vector3d& midf, _Shape* second, const Vector3d& mids,
             double run_time);

    virtual ~_SwapPos() {}

    _Shape* create_target() override {
        return nullptr;
    }

    void interpolate_mobject(double alpha) override;

    void draw(const Graphics2D& ctx) override;

private:
    _Shape* _second;
    Eigen::MatrixXd _f_path;  // first path
    Eigen::MatrixXd _s_path;  // second path
};

#endif // _SWAPPOS_H
