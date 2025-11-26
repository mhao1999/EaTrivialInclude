#ifndef EAKEYFRAME_H
#define EAKEYFRAME_H

#include "EaTrivial_global.h"
#include <Eigen/Dense>

class EATRIVIAL_EXPORT EaKeyframe
{
public:
    EaKeyframe(int idx);
    EaKeyframe(int idx, const Eigen::Vector3d& pos);
    int idx() const { return m_idx; }
    virtual Eigen::Vector3d pos() const {
        return m_pos;
    }

protected:
    int m_idx;
    Eigen::Vector3d m_pos;
};

#endif // EAKEYFRAME_H
