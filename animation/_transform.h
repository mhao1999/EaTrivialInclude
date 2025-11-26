#ifndef _TRANSFORM_H
#define _TRANSFORM_H

#include "EaTrivial_global.h"
#include "_anim.h"

class EATRIVIAL_EXPORT _Transform : public _Anim
{
public:
    _Transform(_Shape* from, _Shape* to, double offset, double run_time);

    _Transform(_Shape* from, _Shape* to, double offset, double run_time, int pathtype);

    virtual ~_Transform() {}

    _Shape* create_target() override;

    void begin() override;

    std::vector<std::vector<_Shape*> > get_all_families_zipped() override;

    void interpolate_mobject(double alpha) override;
    void interpolate_submobject(std::vector<_Shape*> mobs, double alpha) override;

private:
    void init_path_func();

private:
    std::function<MatrixXd(MatrixXd, MatrixXd, double)> path_func;

    _Shape* target_mobject;
    _Shape* target_copy;
};

#endif // _TRANSFORM_H
