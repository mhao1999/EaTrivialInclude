#ifndef _MOVETO_H
#define _MOVETO_H

#include "EaTrivial_global.h"
#include "_transform.h"

class EATRIVIAL_EXPORT _MoveTo : public _Transform
{
public:
    virtual ~_MoveTo() {}

    _MoveTo(_Shape* mobject, double offset, double run_time);
    _MoveTo(_Shape* mobject, _Shape* target, double offset, double run_time, int pathtype);
};

#endif // _MOVETO_H
