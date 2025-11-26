#ifndef _GRAPHICSLIB_H
#define _GRAPHICSLIB_H

#include <memory>
#include <Eigen/Dense>
#include "_constants.h"
#include "EaTrivial_global.h"
#include "geometry/eabbox.h"

using namespace Eigen;
typedef Matrix<double, 3, 4> Matrix34d;

typedef unsigned int color;

enum TypefaceStyle {
  PLAIN = 0,
  BOLD = 1,
  ITALIC = 2,
  BOLDITALIC = BOLD | ITALIC
};

enum PaintType {
    PTLEFT = 0,
    COMPARE = 1,
    PTRIGHT = 2,
    NOTYPE = 3
};

// 渲染文字时的样式
enum TxtStyle {
    TS_REDWRAP = 0,
    TS_CYANWARP = 1,   // 0x00FFFF
    TS_MAROONWRAP = 2, // 0x800000
    TS_YELLOWWRAP = 3, // 0xFFFF00
    TS_GREENWRAP = 4,  // 0x008000
    TS_TEALWRAP = 5,   // 0x008080
    TS_BLUEWRAP = 6,
    TS_PURPLEWRAP = 7, // 0x800080
    TS_FUCHSIAWARP = 8,// 0xFF00FF
    TS_WHITEWRAP = 9,
    TS_BLACKWRAP = 10,
    TS_NONE = 88
};

struct Point {
  float x, y;

  Point() : x(0), y(0) {}

  Point(float x1, float y1) : x(x1), y(y1) {}
};

struct Insets {
  int left, top, right, bottom;

  Insets() : left(0), top(0), right(0), bottom(0) {}

  Insets(int t, int l, int b, int r) : left(t), top(t), right(r), bottom(b) {}

  void set(int t, int l, int b, int r) {
    left = l;
    top = t;
    right = r;
    bottom = b;
  }

  Insets& operator+=(const int offset) {
    left += offset;
    top += offset;
    right += offset;
    bottom += offset;
    return *this;
  }
};

/**
 * Test if the given color is transparent
 */
inline bool istrans(color c) {
  return (c >> 24 == 0);
}

/**
 * Convert #AARRGGBB or #RRGGBB formatted string into color.
 */
inline color decode(const std::string& s) {
  if (s[0] == '#') {
    const std::string x = s.substr(1);
//    std::stringstream ss;
//    ss << std::hex << x;
    color c = std::stoi(x, 0, 16);
//    ss >> c;
    if (s.size() == 7) {
      // set alpha value
      c |= 0xff000000;
    } else if (s.size() != 9) {
      return black;
    }
    return c;
  }
  return black;
}

struct EATRIVIAL_EXPORT Rect {
  float x, y, w, h;

  Rect() : x(0), y(0), w(0), h(0) {}

  Rect(float x1, float y1, float w1, float h1) : x(x1), y(y1), w(w1), h(h1) {}
};

/**
 * Abstract class represents a font.
 */
class EATRIVIAL_EXPORT Font {
public:
  /**
   * Get the font size
   */
  virtual float getSize() const = 0;

  /**
   * Derive font from current font with given style
   *
   * @param style
   *      required style, defined in enum TypefaceStyle,
   *      we use integer type to represents style here
   */
  virtual std::shared_ptr<Font> deriveFont(int style) const = 0;

  /**
   * Check if current font equals another
   */
  virtual bool operator==(const Font& f) const = 0;

  /**
   * Check if current font not equals another
   */
  virtual bool operator!=(const Font& f) const = 0;

  virtual ~Font();

  /**
   * Create font from file
   *
   * @param file
   *      the path of the font file
   * @param size
   *      required font size
   */
//  static Font* create(const std::string& file, float size);

  /**
   * Create font with given name, style and size
   *
   * @param name
   *      the font name
   * @param style
   *      the font style
   * @param size
   *      the font size
   */
//  static std::shared_ptr<Font> _create(const std::string& name, int style, float size);
};

class Graphics2D;
class _Shape;

/**
 * To layout the text that the program cannot recognize.
 */
class EATRIVIAL_EXPORT TextLayout {
public:
  /**
   * Get the layout bounds with current text and font
   *
   * @param bounds
   *      rectangle to retrieve the bounds
   */
  virtual void getBounds(Rect& bounds) = 0;

    virtual void setPos(double x, double y) = 0;

  virtual std::wstring getText() = 0;

  /**
   * Draw the layout
   *
   * @param g2
   *      the graphics (2D) context
   * @param x
   *      the x coordinate
   * @param y
   *      the y coordinate, is basline aligned
   */
  virtual void draw(Graphics2D& g2, float x, float y, DrawPars par) = 0;

  virtual void draw(Graphics2D& g2, float x, float y, TxtStyle ts, DrawPars par) = 0;

  virtual void createShape(int slideIdx, std::vector<_Shape*>& shps, bool useScolorAsFcolor = false) = 0;

  /**
   * Create a TextLayout with given text and font
   *
   * @param src
   *      the text to layout
   * @param font
   *      the specified font
   * @return
   *      new TextLayout
   */
//  static std::shared_ptr<TextLayout> create(const std::wstring& src, const std::shared_ptr<Font>& font);
};

class EATRIVIAL_EXPORT Graphics2D
{
public:

    virtual ~Graphics2D();

    virtual void changeFontSize(double scale) = 0;

    virtual PaintType paintType() const = 0;

    virtual void setPaintType(PaintType tp) = 0;

    virtual void restoreFontSize() = 0;

    virtual void resetTransform() = 0;

    virtual void save() = 0;

    virtual void restore() = 0;

    virtual void setColor(color c) = 0;

    virtual void setBrush(color c) = 0;

    virtual void setColor(int a, int r, int g, int b) = 0;

    virtual void setBrushOfRGBA(int r, int g, int b, int a) = 0;

    virtual void setBrush(int a, int r, int g, int b) = 0;

    virtual void startAntialiasing() = 0;

    virtual void closeAntialiasing() = 0;

    virtual void setDashAnimPen(const Stroke& s, double dashOffset) = 0;

    virtual void setNoPen() = 0;

    virtual void setNoBrush() = 0;

    virtual void setPenForSvg(int r, int g, int b, int a, int width) = 0;

    virtual void setPenOnFly(color c, int width, bool isSolid = true) = 0;

    virtual void setPenOnFly(int r, int g, int b, int a, int width, bool isSolid = true) = 0;

    // 设置浅一点的颜色
    virtual void setLighter(color c)  = 0;

    virtual color getColor() const = 0;

    virtual void setStroke(const Stroke& s) = 0;

    virtual const Stroke& getStroke() const = 0;

    virtual void setStrokeWidth(float w) = 0;

    /**
     * Get the current font
     */
    virtual const Font* getFont() const = 0;

    /**
     * Set the font of the context
     */
    virtual void setFont(const Font* font) = 0;

    virtual void setFontSize(double sz) = 0;

    virtual void setFontSize(double sz, bool bold) = 0;

    virtual void translate(float dx, float dy) = 0;

    virtual void scale(float sx, float sy) = 0;

    /**
     * Rotate the context with the given angle (in radian), with pivot (0, 0).
     *
     * @param angle
     *      angle (in radian) amount to rotate
     */
    virtual void rotate(float angle) = 0;

    virtual void rotate(float angle, bool radian) = 0;

    /**
     * pivot location is px, py
     */
    virtual void rotate(float angle, float px, float py) = 0;

    /**
     * @brief reset transformations
     */
    virtual void reset() = 0;

    /**
     * Get the scale of the context in x-direction
     *
     * @return the scale in x-direction
     */
    virtual float sx() const = 0;

    /**
     * Get the scale of the context in y-direction
     *
     * @return the scale in y-direction
     */
    virtual float sy() const = 0;

    virtual void drawCaret(float x, float y, float h) {}

    /**
     * Draw character, is baseline aligned
     *
     * @param c
     *      specified character
     * @param x
     *      x-coordinate
     * @param y
     *      y-coordinate, is baseline aligned
     */
    virtual void drawChar(wchar_t c, float x, float y) = 0;

    virtual void drawKgBox(wchar_t c) = 0;

    /**
     * Draw text, is baseline aligned
     *
     * @param c
     *      specified text
     * @param x
     *      x-coordinate
     * @param y
     *      y-coordinate, is baseline aligned
     */
    virtual void drawText(const std::wstring& c, float x, float y) = 0;

    /**
     * Draw line
     *
     * @param x1
     *      start point in x-direction
     * @param y1
     *      start point in y-direction
     * @param x2
     *      end point in x-direction
     * @param y2
     *      end point in y-direction
     */
    virtual void drawLine(float x1, float y1, float x2, float y2) const = 0;

    virtual void drawPolygon(const MatrixXd& polygon, int cnt, bool close) const = 0;

    virtual void drawPoints(MatrixXd& pnts) = 0;

    /**
     * Draw rectangle
     *
     * @param x
     *      left position
     * @param y
     *      top position
     * @param w
     *      width
     * @param h
     *      height
     */
    virtual void drawRect(float x, float y, float w, float h) const = 0;

    virtual void drawRect(const Matrix34d& rect) const = 0;

    /**
     * Fill rectangle
     *
     * @param x
     *      left position
     * @param y
     *      top position
     * @param w
     *      width
     * @param h
     *      height
     */
    virtual void fillRect(float x, float y, float w, float h) = 0;

    /**
     * Draw round rectangle
     *
     * @param x
     *      left position
     * @param y
     *      top position
     * @param w
     *      width
     * @param h
     *      height
     * @param rx
     *      radius in x-direction
     * @param ry
     *      radius in y-direction
     */
    virtual void drawRoundRect(float x, float y, float w, float h, float rx, float ry) = 0;

    /**
     * Fill round rectangle
     *
     * @param x
     *      left position
     * @param y
     *      top position
     * @param w
     *      width
     * @param h
     *      height
     * @param rx
     *      radius in x-direction
     * @param ry
     *      radius in y-direction
     */
    virtual void fillRoundRect(float x, float y, float w, float h, float rx, float ry) = 0;

    virtual void drawCircle(float x, float y, float radius) const = 0;

    virtual void drawArc(const Rect &rectangle, int startAngle, int spanAngle) const = 0;

    virtual void drawPie(const Rect &rectangle, int startAngle, int spanAngle) const = 0;

    virtual void drawCubicBezier(const MatrixXd& pnts) const = 0;

    virtual void drawIdEx(const std::string& id, double x, double y, double sx, double sy, bool isStart) = 0;

    virtual void drawId(const std::string& id, float x, float y, float sx, float xy, bool isStart) = 0;

    virtual void drawImage(int x, int y, unsigned char* image) = 0;

    virtual void drawImage(const Rect& target, unsigned char* image) = 0;

    virtual void drawTileImg(const Rect& target, unsigned char* image) = 0;

    virtual void drawImage(const Rect& target, unsigned char* img, const Rect& source) = 0;

    virtual void drawPixmap(const Rect& target, unsigned char* img, const Rect& source) = 0;

    virtual void drawText(const std::string& t, float x, float y) const = 0;

    virtual void drawWaterPrint(int width, int height) = 0;

    virtual void drawTxtBackground(const EaBBox& bbx, TxtStyle ts) = 0;

    virtual void drawLayout(TextLayout* layout, float x, float y) = 0;

    virtual void drawLayout(TextLayout* layout, float x, float y, TxtStyle ts) = 0;

    virtual void drawSvg(double x, double y, NSVGimage* image) = 0;

    virtual void drawVertex(float x, float y, bool isControl) = 0;

    virtual void drawGradient(int currentGradient, double alpha) = 0;

    virtual void drawSinWave(int currentGradient, double alpha) = 0;
};

#endif // _GRAPHICSLIB_H
