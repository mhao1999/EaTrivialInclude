#ifndef _SOLVERANIM_H
#define _SOLVERANIM_H

#include "EaTrivial_global.h"
#include "_anim.h"

class EATRIVIAL_EXPORT _SolverAnim : public _Anim
{
public:
    /**
     * @brief _SolverAnim
     * @param pointId 哪个点需要移动，就是动画作用在哪个点上
     * @param offset
     * @param run_time
     */
    _SolverAnim(int pointId, const Eigen::Vector3d& startPos, const Eigen::Vector3d& endPos,
                double offset, double run_time);

    virtual ~_SolverAnim() {}

    _Shape* create_target() override {
        return nullptr;
    }

    void draw(const Graphics2D& ctx) override;

    void interpolate(int idx, double alpha, double t) override;

private:
    int _pointId;
    Eigen::Vector3d _startPos;
    Eigen::Vector3d _endPos;
    Eigen::Vector3d _currPos;
};

#endif // _SOLVERANIM_H
