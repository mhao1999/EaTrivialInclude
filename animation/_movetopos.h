#ifndef _MOVETOPOS_H
#define _MOVETOPOS_H

#include "EaTrivial_global.h"
#include "_anim.h"

class EATRIVIAL_EXPORT _MoveToPos : public _Anim
{
public:
    _MoveToPos(_Shape* mov, const Vector3d& spos, const Vector3d& epos, double run_time);

    virtual ~_MoveToPos() {}

    _Shape* create_target() override {
        return nullptr;
    }

    void interpolate_mobject(double alpha) override;

    void completed() override;

    void draw(const Graphics2D& ctx) override;

private:
    Eigen::MatrixXd _path;
};

#endif // _MOVETOPOS_H
