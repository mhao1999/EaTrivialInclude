#ifndef _SLIDE_H
#define _SLIDE_H

#include "EaTrivial_global.h"
#include "animation/_anim.h"
#include "geometry/_movable.h"
#include <vector>
#include <QString>
#include <QObject>

class EATRIVIAL_EXPORT _Slide : public QObject
{
    static int currentGradient;
    static double gradientAlpha;

    Q_OBJECT
public:
    std::unordered_map<int, PosAndAffect> finalPositions;  // int key is id of each shape
//    static int g_frames;
    const int FRAME_RATE = 30;
    const double FRAME_DURATION = 1.0/(FRAME_RATE*1.0);
    _Slide(QObject* parent = nullptr);
    _Slide(double dur, const QString& dub, int identty, QObject* parent = nullptr);
    virtual ~_Slide() {}

    void add_anim(int layer, _Anim* anim);

    void add_static_shape(int layer, _Shape* sh) {
        this->_static_shapes[layer].push_back(sh);
    }

    bool needTranslate(_Shape* shp);

    Vector3d getTranslate(_Shape* shp);

    void draw_static_shapes(const Graphics2D& ctx);

    _Anim* get_anim(int layer, int idx) {
        return this->_anims[layer][idx];
    }

    std::map<int, std::vector<_Anim*>> get_anims() {
        return _anims;
    }

    std::map<int, std::vector<_Shape*>> getStaticShapes() const {
        return _static_shapes;
    }

    double get_run_time();

    int id() const { return _id; }

    void draw_dynamic_background1(const Graphics2D& ctx, int& frameNumber);

    void draw_dynamic_background(const Graphics2D& ctx, int& frameNumber);

    void progress_animations(const Graphics2D& ctx, int& frameNumber);

signals:
    void logMessage(const QString& msg);

private:
    std::map<int, std::vector<_Anim*>> _anims;          // key is layer id

    std::map<int, std::vector<_Shape*>> _static_shapes; // key is layer id

    QString _dub;

    // slide总的帧数
    int total_frames;

    // 当前的帧数
    int curr_frame;

    double _dur; // duration

    int _id;
};

#endif // _SLIDE_H
