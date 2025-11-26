#ifndef _LOTTIE_H
#define _LOTTIE_H

#include "EaTrivial_global.h"
#include "_vobject.h"
#include "rlottie/rlottie.h"
#include <QString>
#include <QImage>
#include "animation/_anim.h"
// #include "rlottie/animation.h"

class EATRIVIAL_EXPORT _Lottie : public _Vobject, public _Anim
{
public:
    _Lottie(const QString& url, const Rect& rect, size_t& frameCount, double offset, double runTime);

    _Shape* create_target() override;

    _Lottie* deep_clone() override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

    void begin() override;

    void interpolate(int idx, double alpha, double t) override;

    void draw(const Graphics2D& graph) override;

private:
    void load(const QString& url);

private:
    std::unique_ptr<rlottie::Animation> _anim;
    QImage _image;
    // QString _url;
    Rect _pos;

    size_t _frameCount;
    quint32 _currFrame = 0;
};

#endif // _LOTTIE_H
