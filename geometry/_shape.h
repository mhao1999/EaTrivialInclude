#ifndef _SHAPE_H
#define _SHAPE_H

#include "EaTrivial_global.h"
#include "_graphicslib.h"
#include "main/eakeyframe.h"
#include <Eigen/Dense>

using namespace Eigen;

class EATRIVIAL_EXPORT _Shape
{
public:
    static const int n_points_per_cubic_curve = 4;
    _Shape();
    virtual ~_Shape() {}
    _Shape(std::vector<_Shape*>& vec)
        : submobjects(vec.begin(), vec.end()) {}
    _Shape(double x, double y, int rows, int cols);

    double x0() const { return _x; }
    double y0() const { return _y; }
    void add(_Shape* shp) {
        this->submobjects.push_back(shp);
    }
    virtual void align_data(_Shape* mobject);
    virtual void align_points(_Shape* mobject);
    virtual void align_points_with_larger(_Shape* mobject) {}
    void align_submobjects(_Shape* mobject);
    void apply_points_function_about_point(std::function<void(MatrixXd&)> func);
    void apply_points_function_about_point(std::function<void(MatrixXd&)> func, const Vector3d& about_edge);
    void apply_points_function_about_point(std::function<void(MatrixXd&)> func,
                                           const Vector3d& about_point, bool ispoint);
    virtual MatrixXd get_points_defining_boundary();
    virtual _Shape* deep_clone() = 0;
    int get_id() const { return _id; }
    int layer() const { return _layer; }
    void setLayer(int layer) { _layer = layer; }
    std::vector<Matrix<double, 3, 4> > gen_cubic_bezier_tuples_from_points(MatrixXd points);
    virtual void generate_points(const MatrixXd& ps) {}
    _Type getStp() const { return this->_stp; }
    virtual Vector3d get_critical_point(const Vector3d& direction);
    std::vector<_Shape*> get_family();
    virtual int get_num_curves() { return 1; }
    virtual int get_num_points() { return _pts.cols(); }
    virtual void set_line_type(const PnStyle& styl) {
        _lineType = styl;
    }
    virtual void set_dash_offset(double offset) {
        _dash_offset = offset;
    }
    MatrixXd& get_points() { return this->_pts; }
    std::vector<_Shape*> get_sub_mobjects() { return this->submobjects; }
    int get_sub_mobjects_num() const { return this->submobjects.size(); }
    _Shape* fade(double darkness);
    _Shape* get_target_mobject() {
        return this->target_mobject;
    }
    bool has_points() { return _pts.cols() > 0; }
    virtual bool has_no_points() { return !has_points(); }

    MatrixXd insert_n_curves_to_point_list(int n, MatrixXd pnts);
    _Shape* interpolate(_Shape* mobject1, _Shape* mobject2,
        double alpha, std::function<MatrixXd(MatrixXd, MatrixXd, double)> path_func);
    void interpolate_color(_Shape* mobject1, _Shape* mobject2,
                           double alpha);
    void interpolate_angle(_Shape* mobject1, _Shape* mobject2,
                           double alpha);
    void interpolate_lnwidth(_Shape* mobject1, _Shape* mobject2,
                             double alpha);
    void null_point_align(_Shape* mobject);
    void push_self_into_submobjects();
    void reset_points();
    virtual void draw(const Graphics2D& graph);
    virtual void ondraw_with_bbox(const Graphics2D& graph, double scale = 1.0);
    // virtual void preDraw(Graphics2D& graph, int slideIdx);
    virtual void on_draw(const Graphics2D& graph, double scale = 1.0) = 0;
    // virtual void postDraw(Graphics2D& graph);
    void move_to(const Vector3d& point_or_mobject,
                          const Vector3d& aligned_edge = Vector3d(0.0, 0.0, 0.0),
                          const Vector3d& coor_mask = Vector3d(1.0, 1.0, 1.0));
    std::vector<_Shape*> remove_list_redundancies(std::vector<_Shape*> l);
    void reverse_points();
    void rotate(double angle, const Vector3d& axis, bool clockwise);
    void set_points(const MatrixXd& pts) { this->_pts = pts; }
    // 平移
    virtual void shift(const Vector3d& v3d);
    void scale(double scale_factor, const Vector3d& about_point);
    void scale(double scale_factor);
    void set_dscale(double scl);
    void setSwayOffset(double swayx, double swayy);

    void saveCxt(const Graphics2D& graph);
    void restoreCxt(const Graphics2D& graph);

    virtual void save_color();
    virtual void restore_color();

    virtual void save(); // 主要针对_Tex和_Glyph，进行坐标转换
    virtual void restore(); // 主要针对_Tex和_Glyph，进行坐标转换

    virtual void interpolate_color(int idx, double alpha, double t);

protected:
    MatrixXd _pts;
    MatrixXd _bbxpts;  // bounding box
    double _x, _y;
    double _xoff, _yoff; // used in sway animation
    double _lineWidth;
    double _dash_offset;
    double _angle;
    double _scale;
    double _dscale; // dynamic scale, used in animation, such as zoomin and then restore
    PnStyle _lineType;
    color _strokeColor;
    color _fillColor;
    bool _isfillcolor;
    _Type _stp;

    Matrix<double, 4, 1, Eigen::DontAlign> fill_colors;
    Matrix<double, 4, 1, Eigen::DontAlign> stroke_colors;
    Eigen::Matrix<double, 4, 1, Eigen::DontAlign> _originStrokeColor;
    Eigen::Matrix<double, 4, 1, Eigen::DontAlign> _originFillColor;
    std::vector<_Shape*> submobjects;
    std::vector<EaKeyframe> _keyframes;
    _Shape* target_mobject;
    int _id;  // copy from EaShape
    int _layer = 0;

private:
    void add_n_more_submobjects(int n);
    double get_extremum_along_dim(MatrixXd pnts, int dim = 0, double key = 0.0);
};

#endif // _SHAPE_H
