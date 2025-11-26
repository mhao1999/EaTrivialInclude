#ifndef _ANIM_H
#define _ANIM_H

#include "EaTrivial_global.h"
#include "geometry/_shape.h"
#include <Eigen/Dense>

using namespace Eigen;

class EATRIVIAL_EXPORT _Anim
{
public:
    _Anim(double offset, double run_time);
    _Anim(_Shape* mobject, double offset, double run_time);

    virtual ~_Anim();

    double get_runtime() {
        return this->run_time;
    }

    double start() {
        return this->_start;
    }

    std::vector<_Shape*> get_all_mobjects();
    virtual std::vector<std::vector<_Shape*>> get_all_families_zipped();

    virtual _Shape* create_target() = 0;

    virtual void completed() {}

    _Shape* create_starting_mobject();

    virtual void interpolate(int idx, double alpha, double t);

    virtual void interpolate_mobject(double alpha);

    double get_sub_alpha(double alpha, int index, int num_submobjects);

    virtual void interpolate_submobject(std::vector<_Shape*> mobs, double alpha);
    _Anim* interpolate_submobject(
            _Shape* submob, _Shape* start, _Shape* target_copy,
            double alpha);

    // begin animation
    virtual void begin();

    virtual void end();

    // 动画的绘制
    virtual void draw(const Graphics2D& ctx);

protected:
    _Shape* mobject = nullptr;
    _Shape* starting_mobject = nullptr;

    std::function<double(double, double)> rate_func;

    std::function<MatrixXd(MatrixXd, MatrixXd, double)> path_func;

    double _start = 0.0; // offset, 从什么时间开始，相对于一个slide的
    // 动画运行时间
    double run_time = 1.0;

    int _pathtype = 0; // 0 line, 1 inverse clockwise, 2 clockwise
};

#endif // _ANIM_H

