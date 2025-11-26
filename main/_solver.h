#ifndef _SOLVER_H
#define _SOLVER_H

#include "EaTrivial_global.h"
#include "geometry/_shape.h"
#include <slvs.h>
#include <map>
#include <string>
#include <any>
#include <vector>
#include <QString>

class EATRIVIAL_EXPORT _Solver
{
public:
    _Solver();
    ~_Solver();

    void initSystem();

    void clearSystem();

    bool solveConstraint(int movid, const Eigen::Vector3d& newPos,
                         std::map<int, Eigen::Vector3d>& pointPositions,
                        std::vector<_Constraint>& constraints,
                        std::map<int, std::pair<int, int>>& lineInfo);

    // void draw(const Graphics2D& graph);
    std::map<int, std::pair<double, double>> getSolvedPoints(const std::map<int, Eigen::Vector3d>& pointPositions);

private:
    QString getResultMessage(int result);

private:
    Slvs_System m_sys;

    // std::vector<std::shared_ptr<_Shape>> m_shapes;

    // std::vector<_Constraint> m_constraints;

    int m_dof;
    QString m_lastError;

    // 用于存储求解后的结果
    double m_solvedX1, m_solvedY1;
    double m_solvedX2, m_solvedY2;

    // 用于存储参数映射，支持动态数量的点
    std::map<int, int> m_pointToParamX; // 点ID到X参数索引的映射
    std::map<int, int> m_pointToParamY; // 点ID到Y参数索引的映射
    std::map<int, int> m_paramXToPoint;  // X参数索引到点ID的反向映射（用于快速查找）
    std::map<int, int> m_paramYToPoint;  // Y参数索引到点ID的反向映射（用于快速查找）
};

#endif // _SOLVER_H
