#ifndef _SHIFT_H
#define _SHIFT_H

#include "EaTrivial_global.h"
#include "_anim.h"

class EATRIVIAL_EXPORT _Shift : public _Anim
{
public:
    _Shift(_Shape* mov, const Vector3d& offset, double run_time);

    virtual ~_Shift() {}

    _Shape* create_target() override {
        return nullptr;
    }

    void interpolate_mobject(double alpha) override;

    void draw(const Graphics2D& ctx) override;

private:
    Eigen::MatrixXd _path;
};

#endif // _SHIFT_H
