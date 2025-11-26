#ifndef _VIDEO_H
#define _VIDEO_H

#include "EaTrivial_global.h"
#include "_vobject.h"
#include <QString>

class EATRIVIAL_EXPORT _Video : public _Vobject
{
public:
    _Video();
    _Video(const QString& url, const Vector3d& start, const Vector3d& end,
           double offset, double dur, bool hasAudio);

    _Video* deep_clone() override;

    double dur() const { return _dur; }

    // for video, convert double to pixel position
    int px0();
    int py0();
    int pw();
    bool hasAudio() const { return _audio; }

    const QString& getUrl() const;

    double getOffset() const;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

private:
    QString _url;
    double _offset;
    double _dur;
    bool _audio; // has audio or not
};

#endif // _VIDEO_H
