#ifndef _IMAGE_H
#define _IMAGE_H

#include "EaTrivial_global.h"
#include "_vobject.h"
#include <QImage>

class EATRIVIAL_EXPORT _Image : public _Vobject
{
public:
    _Image();
    _Image(const QImage& image, double x, double y, int id);

    void adjust_size();
    _Image* deep_clone() override;

    void generate_points(const MatrixXd& ps) override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

private:
    QImage _image;

    QImage _scaledImg;

    QRectF _target;

    bool _needScale;
};

#endif // _IMAGE_H
