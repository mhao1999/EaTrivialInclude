#ifndef EABBOX_H
#define EABBOX_H

#include "EaTrivial_global.h"
#include <Eigen/Dense>

class EATRIVIAL_EXPORT EaBBox
{
public:
    EaBBox();
    EaBBox(const EaBBox& box);
    EaBBox(double, double, double, double, double);

    // 赋值运算符
    EaBBox& operator=(const EaBBox& other) {
        if (this == &other) return *this; // 防止自赋值

        // 直接复制基本类型的成员变量
        _x = other._x;
        _y = other._y;
        _w = other._w;
        _h = other._h;
        _d = other._d;

        return *this;
    }

    bool is_valid() const { return _x != std::numeric_limits<double>::max()
                                   && _mx > _x; }

    bool contains_point(double x, double y);
    void reset() {
        _x = std::numeric_limits<double>::max();
        _y = std::numeric_limits<double>::max();
        _mx = -100000;
        _my = -100000;
    }
    void set(double x0, double y0, double x1, double y1, double d);

    void update(const Eigen::Vector3d& pos, double jointRadius) {
        double x = pos.x();
        double y = pos.y();

        _x = std::min((double)_x, x - jointRadius);
        _mx = std::max(_mx, x + jointRadius);  // Right extent
        _y = std::min((double)_y, y - jointRadius);
        _my = std::max(_my, y + jointRadius);
        _w = _mx - _x;
        _h = _my - _y;
    }

    double x() const { return _x; }
    double y() const { return _y; }
    double w() const { return _w; }
    double h() const { return _h; }
    double d() const { return _d; }

    double midx() { return _x + _w / 2; }
    double midy() { return _y + _h / 2; }

    Eigen::Vector3d mid() { return Eigen::Vector3d(midx(), midy(), 0.0); }

    static EaBBox merge(const std::vector<EaBBox>& vec);

    void setOffset(const Eigen::Vector3d& offset);

private:
    double _x;
    double _y;
    double _w;
    double _h;
    double _d;    // depth
    double _mx;   // maxim x
    double _my;   // maxim y
};

#endif // EABBOX_H
