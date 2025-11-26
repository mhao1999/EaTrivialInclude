#ifndef _ISESSION_H
#define _ISESSION_H

#include "EaTrivial_global.h"
#include "atom/atom.h"

class EATRIVIAL_EXPORT _ISession {
public:
    virtual void addInnerTree(int rid, tex::Box* box) = 0;
    virtual bool isDrawAreaFocus() const = 0;
    virtual void setCurrAtom(std::shared_ptr<tex::Atom> atm) = 0;
    virtual void setCurrBox(tex::Atom* atm, tex::Box* bx) = 0;
    virtual std::shared_ptr<tex::Atom> getCurrAtom() = 0;
    virtual tex::Box* getCurrBox() = 0;
    virtual double getPixel16Pt() const = 0;
    virtual double getScaleT() const = 0;
    virtual TeXPos getCurrTexPos() = 0;
};

#endif // _ISESSION_H
