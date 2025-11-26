#ifndef _MOVALONGPATH_H
#define _MOVALONGPATH_H

#include "EaTrivial_global.h"
#include "_anim.h"
#include "geometry/_vobject.h"

class EATRIVIAL_EXPORT _MovAlongPath : public _Anim
{
public:
    _MovAlongPath(_Shape* from, _Vobject* pth, double offset, double run_time);

    virtual ~_MovAlongPath() {}

    _Shape* create_target() override {
        return this->_pth;
    }

    void interpolate_mobject(double alpha) override;

private:
    _Vobject* _pth;
};

#endif // _MOVALONGPATH_H
