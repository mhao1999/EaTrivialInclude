#ifndef _STICKFIGURE_H
#define _STICKFIGURE_H

#include "EaTrivial_global.h"
#include "_shape.h"

// Class for Joints (same as before)
class EATRIVIAL_EXPORT SJoint {
public:
    static constexpr double LEN_HEAD = 0.3;
    static constexpr double LEN_SPINE = 0.3;
    static constexpr double LEN_WAIST = 0.3;
    static constexpr double LEN_UARM = 0.35;
    static constexpr double LEN_LARM = 0.36;
    static constexpr double LEN_ULEG = 0.45;
    static constexpr double LEN_LLEG = 0.45;

    static constexpr double boneWidth = 0.12;   // Thickness of the bone
    static constexpr double jointRadius = 0.055;  // Radius of the joint circles (to cover the joints)

    SJoint() : _parent(nullptr), _pos(0, 0, 0) {}
    SJoint(double x, double y) : _pos(x, y, 0) {}
    // Constructor
    SJoint(const std::string& nm, double length, const Eigen::Vector3d& pos = Eigen::Vector3d(0, 0, 0), double ang = 0.0)
        : _parent(nullptr)
        , _name(nm)
        , _pos(pos), _len(length)
    {
        _angle = ang * M_PI / 180;
    }

    const std::string& name() const { return _name; }

    // Add a child joint
    void addChild(std::shared_ptr<SJoint> child) {
        child->_parent = this;  // Set the parent of the child
        _children.push_back(child);
    }

    // 深拷贝克隆函数
    std::shared_ptr<SJoint> clone() const {
        auto new_joint = std::make_shared<SJoint>();  // 创建新节点
        for (const auto& child : _children) {         // 对每个子节点进行克隆
            auto cloned_child = child->clone();
            new_joint->_children.push_back(cloned_child);
            cloned_child->setParent( new_joint.get() );   // 设置新父节点指针
        }
        return new_joint;                            // 返回新创建的节点
    }

    // Recursively update the positions of this joint and all its children
    void updatePosition(const Eigen::Vector3d& parentPosition, float parentAngle);

    Eigen::Matrix3d rotateMatrix();

    const Eigen::Vector3d& getPosition() const { return _pos; }
    const Eigen::Vector3d& position() const { return _pos; }
    const Eigen::Vector3d& parentPos() const { return _parent->position(); }
    void setPosition(const Eigen::Vector3d& pos) { _pos = pos; }
    void setPosition(double x, double y) { _pos = Eigen::Vector3d(x, y, 0); }

    void setAngle(double newAng) { _angle = newAng; }
    double angle() const { return _angle; }

    void setLen(double len) { _len = len; }
    double len() const { return _len; }

public:
    SJoint* parent() { return _parent; }
    void setParent(SJoint* p) { _parent = p; }
    std::vector<std::shared_ptr<SJoint>>& children() { return _children; }

private:
    SJoint* _parent;
    std::vector<std::shared_ptr<SJoint>> _children;
    std::string _name;

    Eigen::Vector3d _pos;
    double _angle;
    double _len;
};

class EATRIVIAL_EXPORT _StickFigure : public _Shape
{
public:
    _StickFigure(std::shared_ptr<SJoint>& root);

    _StickFigure* deep_clone() override;
    double distance(const Eigen::Vector3d& a, const Eigen::Vector3d& b) {
        return std::sqrt(std::pow(b.x() - a.x(), 2) + std::pow(b.y() - a.y(), 2));
    }
    void drawJoints(Graphics2D& graph, const std::shared_ptr<SJoint>& joint);

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

private:
    std::shared_ptr<SJoint> _hip;
};

#endif // _STICKFIGURE_H
