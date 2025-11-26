#ifndef _SOLINE_H
#define _SOLINE_H

#include "EaTrivial_global.h"

#include "_soshape.h"
#include "_sopoint.h"

class EATRIVIAL_EXPORT _SoLine : public _SoShape
{
public:
    _SoLine();
    _SoLine(int sid, int eid, double lnwidth, PnStyle lntype, color strokecolor, int id);

    int getStartId() const { return _sid; }
    int getEndId() const { return _eid; }

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

private:
    int _sid;
    int _eid;
    std::shared_ptr<_SoPoint> _startPoint = nullptr;
    std::shared_ptr<_SoPoint> _endPoint = nullptr;

};

#endif // _SOLINE_H
