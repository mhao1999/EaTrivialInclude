#ifndef _PATH_H
#define _PATH_H

#include "EaTrivial_global.h"
#include "_utility.h"
#include <Eigen/Dense>

using namespace Eigen;

class EATRIVIAL_EXPORT _MovePath
{
public:
    static MatrixXd straight_path(MatrixXd start_points, MatrixXd end_points, double alpha);

    static std::function<MatrixXd(MatrixXd, MatrixXd, double)> path_along_arc(double arc_angle, const Vector3d& axis=Vector3d(0.0, 0.0, 1.0));
};

#endif // _PATH_H
