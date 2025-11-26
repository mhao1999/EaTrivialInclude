#ifndef _MOVABLE_H
#define _MOVABLE_H

#include "EaTrivial_global.h"
#include <Eigen/Dense>
#include "eabbox.h"
#include "_graphicslib.h"
#include "xml/tinyxml2.h"

/**
 * @brief The PosAndAffect class
 * 在某个slide，对于某个shape，如果有动画影像该shape的位置
 * 则affect为true，否则为false
 */
class EATRIVIAL_EXPORT PosAndAffect {
public:
    PosAndAffect() {

    }

    PosAndAffect(const Vector3d& p, bool a)
        : pos(p)
        , affect(a)
    {

    }

    Vector3d pos;
    bool affect;
};

/**
 * @brief The _Movable class
 * 单个字符也可以当作桌面上的可移动的元素
 *
 */
class EATRIVIAL_EXPORT _Movable {
public:
    _Movable() {
        lcursor << 0.0, 0.0, 0.0;
        ccursor << 0.0, 0.0, 0.0;
        m_visible = true;
    }

    virtual void changeColor(int clr) = 0;

    virtual void onAnimTimeout() {}

    virtual bool isAnimated() const { return false; }

    virtual void changeFColor(int clr) = 0;

    // virtual std::shared_ptr<_Movable> deepCloneSptr() = 0;

    virtual _Movable* deepClone() = 0;

    virtual Eigen::Vector3d getLocation() const = 0;

    // target of move_to
    virtual Eigen::Vector3d pos() const = 0;

    virtual EaBBox getBBox() = 0;

    virtual EaBBox computeAABB() = 0;  // calculate AABB to put into rtree

    virtual bool isPointInRotatedBox(double x, double y) = 0;

    virtual int getNumId() const = 0;

    virtual int layer() const = 0;

    virtual void setLayer(int layer) = 0;

    virtual bool is_valid() = 0;

    virtual bool contains(double x, double y) = 0;

    virtual void beginDrag(double x, double y) = 0;

    virtual void calcBBox() = 0;

    virtual bool created() = 0;

    virtual void changeType(int tp) = 0;

    virtual int getMathType() const = 0;

    virtual double getScale() const = 0;

    virtual void setScale(double s) = 0;

    virtual void move_to(const Eigen::Vector3d& point_or_mobject,
       const Eigen::Vector3d& aligned_edge = Eigen::Vector3d(0.0, 0.0, 0.0),
       const Eigen::Vector3d& coor_mask = Eigen::Vector3d(1.0, 1.0, 1.0)) = 0;

    virtual bool onPress(double x, double y) = 0;

    virtual bool onDrag(double x, double y) = 0;

    // 解决EaBoxes拖拽时，不需要缩放的情况，还不能直接用Box的onDrag，比如CharBox用的也是基类的
    // 除以一个scl
    virtual bool onDragDirect(double x, double y) = 0;

    virtual bool drag(double x, double y) = 0;

    virtual bool onMove(double x, double y) = 0;

    virtual void onRelease(double x, double y) = 0;

    virtual void rotate(double angle, const Eigen::Vector3d& axis, bool clockwise) = 0;

    virtual void scale(double scale_factor) = 0;

    virtual void visible(bool vsbl) { m_visible = vsbl; }

    virtual bool isVisible() const { return m_visible; }

    virtual void onDraw(Graphics2D& g2, float x, float y, DrawPars par, bool isStart) = 0;

    virtual void onDraw(Graphics2D& g2, double scale) = 0;

    virtual void draw(const Graphics2D& graph, DrawPars par, bool isStart) = 0;

    virtual double x() = 0;  // for search in rtree

    virtual double y() = 0;  // for search in rtree

    virtual double angle() = 0; // for rotation

    virtual double x1() = 0;  // for search in rtree

    virtual double y1() = 0;  // for search in rtree

    virtual double w() = 0;

    virtual double d() = 0;

    virtual double h() = 0;

    virtual void serialize(tex::tinyxml2::XMLDocument& doc, tex::tinyxml2::XMLElement* parent) const = 0;

    // virtual void deserialize(const tex::tinyxml2::XMLElement *element) = 0;

protected:
    Matrix<double, 3, 1, Eigen::DontAlign> lcursor;
    Matrix<double, 3, 1, Eigen::DontAlign> ccursor;

    bool m_visible;
};

#endif // _MOVABLE_H
