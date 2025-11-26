#ifndef _GLYPH_H
#define _GLYPH_H

#include "EaTrivial_global.h"
#include "_geometry.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_BBOX_H

/**
 * @brief The _GlyT enum
 * type of glyph, chinese, symbol, etc
 */
enum _GlyT {
    GLY_CN = 0,
    GLY_SYM = 1,
    GLY_SHAPE = 2
};

/**
 * @brief The _Glyph class
 * svg glyph, construct from objects
 * like CharBox
 * 由CharBox生成Glyph，字符、style，位置
 * 高度，深度，偏移量，字体，
 * fontId, _size, _x, _y, color,
 */
class EATRIVIAL_EXPORT _Glyph : public _Geometry
{
public:
    _Glyph() { _stp = _Type::_GLYPH; }
    virtual ~_Glyph() {}

    /**
     * @brief _Glyph
     * @param face, 是为了获取字形轮廓
     */
    _Glyph(FT_Face face, _GlyT tp, wchar_t c,
           float x, float y, double xorigin, double yorigin,
           color clr, float scale);
    _Glyph(double x, double y, int rows, int cols);
    _Glyph(const _Glyph& glyph);
    virtual _Glyph* deep_clone() override;

    void save() override;
    void restore() override;
    virtual void loadChar(double fontSize, double scl);
    virtual void generate_points(const MatrixXd& ps) override;
    virtual void on_draw(const Graphics2D& graph, double scale = 1.0) override;
    void ondraw_with_bbox(const Graphics2D& graph, double scale = 1.0) override;
    void setFontSize(int fontSize) {
        this->_fontSize = fontSize;
    }
    virtual void setXY(double scl);

protected:
    _GlyT _tp; // glyph type
    FT_Face _face;
    MatrixXd _ptsorigin;
    int _fontSize;
    wchar_t _c;
    double _xorigin;
    double _yorigin;
    // float _scale;
};

#endif // _GLYPH_H
