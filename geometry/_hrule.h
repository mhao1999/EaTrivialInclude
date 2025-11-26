#ifndef _HRULE_H
#define _HRULE_H

#include "EaTrivial_global.h"
#include "_glyph.h"

class EATRIVIAL_EXPORT _Hrule : public _Glyph
{
public:
    _Hrule(_GlyT tp, double height, double width,
           float x, float y, double xorigin, double yorigin, color clr,
           float scale);

    virtual ~_Hrule() {}

    _Hrule(const _Hrule& hrule);

    _Hrule* deep_clone() override;

    void loadChar(double fontSize, double scl) override;

    void generate_points(const MatrixXd& ps) override;

    // void on_draw(const Graphics2D& graph, double scale = 1.0) override;

    void setXY(double scl) override;

private:
    // height
    double _h;

    // width
    double _w;

    double _scl;
};

#endif // _HRULE_H
