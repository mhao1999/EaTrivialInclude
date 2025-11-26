#ifndef _VOBJECT_H
#define _VOBJECT_H

#include "EaTrivial_global.h"
#include <geometry/_shape.h>

class EATRIVIAL_EXPORT _Vobject : public _Shape
{
public:
    _Vobject();
    _Vobject(std::vector<_Shape*>& children) : _Shape(children){}
    _Vobject(double x, double y, int rows, int cols);

    void align_points(_Shape* mobject) override;
    static bool consider_points_equals_2d(Vector3d p0, Vector3d p1);
    static std::vector<MatrixXd> _gen_subpaths_from_points(MatrixXd& points);
    std::vector<Vector3d> get_anchors();
    std::vector<Matrix<double, 3, 4> > get_cubic_bezier_tuples();
    MatrixXd get_nth_subpath(std::vector<MatrixXd>& path_list, int n);
    MatrixXd get_points_defining_boundary() override;
    std::vector<Vector3d> get_start_anchors();
    std::vector<Vector3d> get_end_anchors();
    std::vector<MatrixXd> get_subpaths_from_points(MatrixXd& points);
    void add_line_to(const Vector3d& point);
    void add_cubic_bezier_curve_to(const Vector3d& handle1, const Vector3d& handle2, const Vector3d& anchor);
    void append_points(const std::vector<Vector3d>& points);
    void append_points(const MatrixXd& points);
    Vector3d get_last_point();
    bool has_new_path_started(int sz) {
        return sz % n_points_per_cubic_curve == 1;
    }

    bool has_new_path_started() {
        return this->curr_cols % n_points_per_cubic_curve == 1;
    }

    virtual int get_num_curves() override {
        return this->_pts.cols() / n_points_per_cubic_curve;
    }

    virtual MatrixXd get_nth_curve_points(int n);
    void pointwise_become_partial(_Vobject* vmobject, double a, double b);
    Vector3d point_from_proportion(double alpha);

protected:
    int curr_cols = 0; // current points columns, this is changed in real time

};

#endif // _VOBJECT_H
