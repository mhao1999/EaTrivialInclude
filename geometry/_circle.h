#ifndef _CIRCLE_H
#define _CIRCLE_H

#include "EaTrivial_global.h"
#include "_arc.h"

class EATRIVIAL_EXPORT _Circle : public _Arc
{
public:
    _Circle();
//    _Circle(double x, double y, double r);
    _Circle(const MatrixXd& pts, double r,
            double lnwidth,
            color strokecolor, color fillcolor, int id);

    _Circle* deep_clone() override;

//    void generate_points(const MatrixXd& ps) override;

    /**
     * @brief on_draw绘制到QImage上面
     * 生成动画
     * @param graph
     */
//    void on_draw(const Graphics2D &graph, double scale = 1.0) override;
//    void set_anchors_and_handles(std::vector<Matrix<double, 3, 8> > vecMatrix);

//private:
//    double _r;
};

class EATRIVIAL_EXPORT _SemiCircle : public _Geometry
{
public:
    _SemiCircle();
    _SemiCircle(double x, double y, double x1, double y1);
    _SemiCircle(const MatrixXd& pts, double lnwidth,
                color strokecolor, color fillcolor);

    _SemiCircle* deep_clone() override;

    void generate_points(const MatrixXd& ps) override;

    /**
     * @brief on_draw绘制到QImage上面
     * 生成动画
     * @param graph
     */
    void on_draw(const Graphics2D &graph, double scale = 1.0) override;
//    void set_anchors_and_handles(std::vector<Matrix<double, 3, 8> > vecMatrix);

};

class EATRIVIAL_EXPORT _CircularArc : public _Geometry
{
public:
    _CircularArc();
    _CircularArc(double x, double y, double x1, double y1);
    _CircularArc(const MatrixXd& pts, double lnwidth,
                color strokecolor, color fillcolor);

    _CircularArc* deep_clone() override;

    void generate_points(const MatrixXd& ps) override;

    /**
     * @brief on_draw绘制到QImage上面
     * 生成动画
     * @param graph
     */
    void on_draw(const Graphics2D &graph, double scale = 1.0) override;
//    void set_anchors_and_handles(std::vector<Matrix<double, 3, 8> > vecMatrix);

};

#endif // _CIRCLE_H
