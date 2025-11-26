#ifndef _SESSION_H
#define _SESSION_H

#include "EaTrivial_global.h"
#include "_graphicslib.h"
#include "animation/_slide.h"
#include "common.h"
#include "atom/atom_basic.h"
#include "geometry/solver/_soline.h"
#include "_solver.h"
//#include "atom/box.h"
#include "_ISession.h"
#include <cstring>
#include <map>
#include <qimage.h>
#include <QDebug>
#include <QProcess>

class _Video;

class EATRIVIAL_EXPORT _Background {
public:
    _Background()
        : _path("")
        , _isTile(false)
    {}

    _Background(const QString p, bool istile)
        : _path(p)
        , _isTile(istile)
    {}

    QString _path;
    bool _isTile;
};

class EATRIVIAL_EXPORT _Session : public QObject
{
    Q_OBJECT
public:
    // from render.h
    static float _defaultSize;
    static float _magFactor;

    static _Session *getInstance() {
        if (!instance) {
            instance = new _Session;
        }

        return instance;
    }

    void init();

    // 引入scl参数是为了解决EaBoxes里面的盒子
    // 它们的坐标已经计算好了，不需要再和_scale进行计算了
    double calcGlyphX(double x, bool scl);
    double calcGlyphY(double y, bool scl);

    void config(color bgclr);

    ~_Session();

    static QColor colorToQColor(color clr);

    void copyMp4s(std::vector<_Video*>& mp4s);

    void adjustLayoutSettings(int width, int height) {
        pixel_width = width;
        pixel_height = height;
        if (width > height) {
            FRAME_HEIGHT = 8;
            // pixelaspratio = 1.779167;
            pixelaspratio = 1.777778;
            FRAME_WIDTH = 14.233333;
        } else {
            FRAME_HEIGHT = 14.233333;
            // pixelaspratio = 0.562061;
            pixelaspratio = 0.5625;
            FRAME_WIDTH = 8;
        }

        this->init();
    }

    void adjustLayoutSettings(const QString& mode) {
        if (mode == "pc") {
            // pixel_width = 854;
            // pixel_height = 480;
            if (_isValid == false) {
                pixel_width = 854;
                pixel_height = 480;
            } else {
                pixel_width = 1920;
                pixel_height = 1080;
            }
            FRAME_HEIGHT = 8;
            // pixelaspratio = 1.779167;
            pixelaspratio = 1.777778;
            FRAME_WIDTH = 14.233333;
        } else {
            // pixel_width = 480;
            // pixel_height = 854;
            if (_isValid == false) {
                pixel_width = 480;
                pixel_height = 854;
            } else {
                pixel_width = 1080;
                pixel_height = 1920;
            }
            FRAME_HEIGHT = 14.233333;
            // pixelaspratio = 0.562061;
            pixelaspratio = 0.5625;
            FRAME_WIDTH = 8;
        }

        this->init();
    }

    void clear();

    void add_video(_Video* video);

    void clear_anims(bool isTransparent, color bgClr, const _Background& bgPath, bool isValid);

    void addAnim(_Anim* anim, int slideIdx, int layer) {
        this->_slides[slideIdx]->add_anim(layer, anim);
    }

    void addRowAtom(int i, tex::sptr<tex::RowAtom> ra) {
        if (m_rowatom_map.find(i) == m_rowatom_map.end()) {
            m_rowatom_map.insert(std::pair<int, tex::sptr<tex::RowAtom>>(i, ra));
        }
    }

    void addToTree(int rid, tex::Box* box) {
        _isession->addInnerTree(rid, box);
    }

    int assignRowAtomId() {
        return ++g_rowatom_id;
    }

    bool isMatched() const {
        return _matched;
    }

    void clearMatching() {
        _matching = L"";
    }

    void addMatching(const std::wstring& ltx) {
        _matching += ltx;
    }

    const std::wstring& matching() const {
        return _matching;
    }

    const std::wstring& matchedLatex() const {
        return _matchedLatex;
    }

    void clearMatchedLatex() {
        _matched = false;
        _matchedLatex = L"";
        _matching = L"";
    }

    void setIsValid(bool valid) {
        _isValid = valid;
    }

    void setMatchedLatex(const std::wstring& ltx) {
        _matched = true;
        _matchedLatex = ltx;
    }

    int getRowAtomId() const {
        return g_rowatom_id;
    }

    tex::sptr<tex::RowAtom> getRowAtom(const std::shared_ptr<tex::Atom>& atm) {
        int rowatomid = atm->getRowAtomId();

        if (m_rowatom_map.find(rowatomid) != m_rowatom_map.end()) {
            return m_rowatom_map[rowatomid];
        }

        return tex::sptr<tex::RowAtom>(nullptr);
    }

    void setCurrAtom(tex::sptr<tex::Atom> atm);

    tex::Box* getCurrBox() {
        return _isession->getCurrBox();
    }

    _Slide* getCurrSlide() {
        return _currSlide;
    }

    int getCurrSlideIdx() {
        return _currSlide->id();
    }

    void setCurrBox(tex::Atom* atm, tex::Box* bx) {
        _isession->setCurrBox(atm, bx);
    }

    void del(tex::sptr<tex::RowAtom> rowAtom);

    void setISession(_ISession* session) {
        this->_isession = session;
    }

    _Slide* getUSlideByIdx(float dur, const QString& dub, int idx) {
        if (_slides.size() <= idx) {
            this->add_slide(new _Slide(dur, dub, idx));
        }

        return _slides[idx];
    }

    void set_off_render_transform();

    std::vector<_Slide*> uslides() const { return this->_slides; }

    void add_slide(_Slide* slide) {
        _slides.push_back(slide);
    }

    QPainter* get_painter() {
        return this->image_painter;
    }

    QPainter* get_backPainter() {
        return this->back_painter;
    }

    // 从主程序传入的视频的x坐标要转换到屏幕像素坐标
    int denormalizeX(double x) {
        return (int)((x + FRAME_WIDTH / 2.0) / m_inputScaleX);
    }

    // 从主程序传入的视频的x坐标要转换到屏幕像素坐标
    int denormalizeY(double y) {
        return (int)((y - FRAME_HEIGHT / 2.0) / (-m_inputScaleX));
    }

    bool isValid() const { return _isValid; }

    float normalizeW(float w) {
        return w * m_inputScaleX;
    }

    int denormalizeW(double w) {
        return (int)(w / m_inputScaleX);
    }

    float normalizeH(float h) {
        return -h * (-m_inputScaleX);
    }

    void setParas(double dpi, double scalex, const QString& mp4path, const QString& movieDir, const QString& animpath, const QString& dubMp4Path) {
        m_dpi = dpi;
        m_inputScaleX_orig = scalex;
        m_inputScaleX = _Session::FRAME_WIDTH / _Session::pixel_width;
        _mp4Path = mp4path;
        _movieDir = movieDir;
        _animPath = animpath;
        _dubMp4Path = dubMp4Path;
    }

    const QString& getCurFilePath() const {
        return _curFilePath;
    }

    double getIScaleXOrig() const {
        return m_inputScaleX_orig;
    }

    TeXPos getCurrTexPos() {
        return _isession->getCurrTexPos();
    }

    double getPixel16Pt() const {
        return _isession->getPixel16Pt();
    }

    double getPixelSize(int fontSize) {
        return (m_dpi * fontSize) / 72.0;
    }

    double getScaleT() const {
        return _isession->getScaleT();
    }

    double getIScaleX() const {
        return m_inputScaleX;
    }

    Graphics2D& getBackGraph() {
        return *(this->backGraph);
    }

    void drawSolver(const Graphics2D& ctx);

    void solveConstraint(int pointId, const Eigen::Vector3d& pos);

    void set_graph(Graphics2D* g, Graphics2D* bg) {
        this->graph = g;
        this->backGraph = bg;
    }

    void set_transform(const QTransform& transform) {
        this->m_gTransform = transform;
    }

    void add_soShapes(tex::sptr<_SoShape> sh);

    std::shared_ptr<_SoPoint> getSoPoint(int id);

    void add_constraints(std::vector<_Constraint>& constraints);

    void begin_animations();

    void progress_animations(AudioType hasDub);

    void end_animations();

    void open_movie_pipe(int imgrows, const QString& file_path);

    void background_to_static();

    void refresh_background_from_pixel();

    void refresh_background_fromstatic() {
        std::memcpy(background, static_image, m_stride * pixel_height);
    }

    void refresh_staticimage() {
        std::memcpy(static_image, pixel_array, m_stride * pixel_height);
    }

    void write_one_pixel();

    void write_frame();

    void closePipe();
public slots:
    void emitLogMessage(const QString& log);

signals:
    void logMessage(const QString& msg);

private:
    _Session(QObject *parent = nullptr);

public:
    static int pixel_width;
    static int pixel_height;
    static double FRAME_HEIGHT;
    static double pixelaspratio; // 854 / 480, 宽除以高
    static double FRAME_WIDTH; // 8 * 1.779167

private:
    static _Session *instance;

    Graphics2D *graph;
    Graphics2D *backGraph;
    QPainter* image_painter;
    QPainter* back_painter;
    _ISession* _isession;

    _Solver _solver;

    int g_rowatom_id;

    int _frame_number = 0; // render background animation

    std::map<int, tex::sptr<tex::RowAtom>> m_rowatom_map;
//    std::map<int, tex::sptr<tex::Atom>> m_boxatom_map;

    // 下面两个变量是跟踪光标位置的
    // 方便插入字符的
//    tex::sptr<tex::Atom> m_currSAtom; // end box
//    tex::Box* m_currSBox; // start box

    tex::sptr<tex::Atom> m_currEAtom; // end atom
    tex::Box* m_currEBox; // end box

    // 打开ffmpeg的stdin，写入每一帧数据
    // FILE *pPipe;
    QProcess* ffmpegProcess = nullptr;

    QImage *image_surface;
    QImage *back_surface; // used to render dynamic background animation

    QColor _bgColor;

    QString _mp4Path;
    QString _movieDir;
    QString _animPath;
    QString _dubMp4Path; // result.mp4, and it will together with audio.mp3 to get video.mp4
                         // video.mp4 and srt file to get sample.mp4
    QString _curFilePath;

    std::vector<_Slide*> _slides;

    std::vector<_Video*> _videos;

    // for solver shapes
    std::map<int, tex::sptr<_SoPoint>> _soPoints;
    std::map<int, tex::sptr<_SoLine>> _soLines;
    std::map<int, tex::sptr<_SoShape>> _soShapes;

    std::vector<_Constraint> _constraints;

    _Slide* _currSlide;

    // 854 * 480 * 4 screen
    unsigned char * background;

    // 备份的背景数组
    unsigned char * pixel_array;

    // 中间图像层数组
    unsigned char * static_image;

    std::vector<_Slide*>::iterator _slideIter;

    bool _matched;
    std::wstring _matching;
    std::wstring _matchedLatex;

    bool _isValid = false; // software is legal or not, passed from HelloAnim

    QTransform m_gTransform;

    _Background m_bg;

    double m_dpi;
    double m_inputScaleX;
    double m_inputScaleX_orig; // come from EaSession

    // 16pt字体在当前屏幕的像素大小
    // 用于设置svg字体的显示大小
//    double m_pixel16Pt;

    int m_stride;

    // 是否生成透明动画
    bool m_isTransparent;

//    bool m_isDrawAreaFocus;
};

#endif // _SESSION_H
