#ifndef _CONSTANTS_H
#define _CONSTANTS_H

#include <Eigen/Dense>
#include <string>
#include <map>
#include <any>

typedef unsigned int color;

static const double STRAIGHT_PATH_THRESHOLD = 0.01;

static const color trans = 0x00000000;
static const color black = 0xff000000;
static const color white = 0xffffffff;
static const color grey = 0xff808080;
static const color orange = 0xffed7014;
static const color red = 0xffff0000;
static const color green = 0xff00ff00;
static const color blue = 0xff0000ff;
static const color yellow = 0xffffff00;
static const color cyan = 0xff00ffff;
static const color magenta = 0xffff00ff;
static const color aqua = 0xff00ffff;
static const color blueviolet = 0xff8a2be2;
static const color hotpink = 0xffff69b4;
static const color light_grey = 0xffbbbbbb;

static const color TRANS = trans;
static const color BLACK = black;
static const color WHITE = white;
static const color RED = red;
static const color GREEN = green;
static const color BLUE = blue;
static const color YELLOW = yellow;
static const color CYAN = cyan;
static const color MAGENTA = magenta;
static const color AQUA = aqua;
static const color BLUEVIOLET = blueviolet;
static const color HOTPINK = hotpink;
static const color LIGHT_GREY = light_grey;
static const float INIT_LINE_WIDTH = 2.0f;
static const int COLOR_SIZE = 4;

inline color argb(int a, int r, int g, int b) {
  return (a << 24) | (r << 16) | (g << 8) | b;
}

inline color rgba(int r, int g, int b, int a) {
  return (r << 24) | (g << 16) | (b << 8) | a;
}

inline color rgb(int r, int g, int b) {
  return argb(0xff, r, g, b);
}

inline color argb(float a, float r, float g, float b) {
  return argb((int)(a * 255), (int)(r * 255), (int)(g * 255), (int)(b * 255));
}

// from abgr, the parameter is abgr format
inline color argb(uint32_t const c, float const o) {
    uint8_t a = (c >> 24) & 0xFF;
    uint8_t b = (c >> 16) & 0xFF;
    uint8_t g = (c >> 8) & 0xFF;
    uint8_t r = c & 0xFF;
    // 调整透明度
    uint8_t new_a = static_cast<uint8_t>(std::round(o * a));

    // 重新组合为 ARGB 格式
    return (new_a << 24) | (r << 16) | (g << 8) | b;
}

inline color rgba(float r, float g, float b, float a) {
  return rgba((int)(r * 255), (int)(g * 255), (int)(b * 255), (int)(a * 255));
}

inline color rgb(float r, float g, float b) {
  return argb(1.f, r, g, b);
}

inline int color_a(color c) {
    return c >> 24;
}

inline int color_r(color c) {
    return c >> 16 & 0x00ff;
}

inline int color_g(color c) {
  return c >> 8 & 0x0000ff;
}

inline int color_b(color c) {
  return c & 0x000000ff;
}

inline color cmyk(float c, float m, float y, float k) {
  float kk = 1.f - k;
  return rgb(kk * (1 - c), kk * (1 - m), kk * (1 - y));
}

static const double FONT_PT = 16.0;

// static const int pixel_width = 854;
// static const int pixel_height = 480;
// static const double FRAME_HEIGHT = 8;
// static const double pixelaspratio = 1.779167; // 854 / 480, 宽除以高
// static const double FRAME_WIDTH = 14.233333; // 8 * 1.779167
static const double SMALL_BUFF = 0.1;
static const double MED_SMALL_BUFF = 0.25;
static const double MED_LARGE_BUFF = 0.5;
static const double LARGE_BUFF = 1;
static const double DEFAULT_MOBJECT_TO_EDGE_BUFFER = MED_LARGE_BUFF;

static const char* cnfont = "fonts/cn/SourceHanSansCN-VF.ttf";

enum AudioType {
    AU_NONE = 0,
    AU_DUB = 1,
    AU_ATTCHMP3 = 2,
    AU_DUBMP3 = 3
};

inline AudioType operator|(AudioType lhs, AudioType rhs) {
    return static_cast<AudioType>(static_cast<std::underlying_type<AudioType>::type>(lhs) | static_cast<std::underlying_type<AudioType>::type>(rhs));
}

inline AudioType& operator|=(AudioType& lhs, AudioType rhs) {
    lhs = lhs | rhs;
    return lhs;
}

enum _Type {
    _GLYPH,   // single glyph
    _SHAPE,   // geometry shape
    _TEX,     // glyph string
    _CNSTR,   // chinese string
    _IMG,     // image
    _PATH,    // path of a svg file
    _SVG,     // SVG file
    _BEZIER,  // bezier
    _VIDEO,   // video
    _SO_POINT,// solve space point
    _SO_LINE  // solve space line
};

enum ANIM_TYPE {  // 动画种类越来越多
    ANIM_TRANFORM = 0,  // 变形类的
    ANIM_TWOLEFT = 1,   // 两个都在左边的，比如交换类的
    ANIM_MOVEALONG = 2,
    ANIM_LEFT = 3,      // 只有左边有变化的
    ANIM_RIGHT = 4,     // 只有右边有变化的
};

enum TeXEditMode {
    TE_NONE = 0,
    TE_INSERT_BEFORE = 1,
    TE_APPEND = 2
};

enum Cap {
    CAP_BUTT,
    CAP_ROUND,
    CAP_SQUARE
};

enum Join {
    JOIN_BEVEL,
    JOIN_MITER,
    JOIN_ROUND
};

enum DrawPars {
    NOPAR = 0,
    DRAW_BOX = 1,  // RENDER OUTLINE BOX
    DRAW_SELECT = 2,  // SELECTED
    DRAW_ARROWTIP =3   // draw arrow triangle
};

enum PnStyle {
    NOPEN = 0,
    SOLID = 1,
    DASHED = 2,
    DASH_ANIM = 3,
    CUSTOM = 4
};

enum ArrowType {
    NOARROW = 0,
    STARTARROW = 1,     // start arrow
    ENDARROW = 2,       // end arrow
    DARROW = 3,         // double arrow
    VERTSARR = 4,       // vert start arrow
    VERTEARR = 5,       // vert end arrow
    VERTDARR = 6        // vert double arrow
};

struct TeXPos {
    double _x;
    double _y;
    double _px; // post x，左移一半包围盒宽度之后的坐标
    double _py; // post y, 下移一半包围盒高度之后的坐标
    double _scale;  // 16 pt, 22 pt, etc. related to the Slider

    void set(double x, double y, double px, double py, double scale) {
        _x = x;
        _y = y;
        _px = px;
        _py = py;
        _scale = scale;
    }
};

struct Stroke {
    float lineWidth;
    float miterLimit;
    Cap cap;
    Join join;
    PnStyle style;

    Stroke()
        : lineWidth(INIT_LINE_WIDTH), miterLimit(0), cap(CAP_ROUND), join(JOIN_ROUND) {}

    Stroke(float w, Cap c, Join j, float ml = 0, PnStyle s = SOLID)
        : lineWidth(w), miterLimit(ml), cap(c), join(j), style(s) {}

    void setStroke(float w, Cap c, Join j, float ml = 0) {
      lineWidth = w;
      cap = c;
      join = j;
      miterLimit = ml;
    }
};

enum NSVGpaintType {
    NSVG_PAINT_UNDEF = -1,
    NSVG_PAINT_NONE = 0,
    NSVG_PAINT_COLOR = 1,
    NSVG_PAINT_LINEAR_GRADIENT = 2,
    NSVG_PAINT_RADIAL_GRADIENT = 3
};

enum NSVGspreadType {
    NSVG_SPREAD_PAD = 0,
    NSVG_SPREAD_REFLECT = 1,
    NSVG_SPREAD_REPEAT = 2
};

enum NSVGlineJoin {
    NSVG_JOIN_MITER = 0,
    NSVG_JOIN_ROUND = 1,
    NSVG_JOIN_BEVEL = 2
};

enum NSVGlineCap {
    NSVG_CAP_BUTT = 0,
    NSVG_CAP_ROUND = 1,
    NSVG_CAP_SQUARE = 2
};

enum NSVGfillRule {
    NSVG_FILLRULE_NONZERO = 0,
    NSVG_FILLRULE_EVENODD = 1
};

enum NSVGflags {
    NSVG_FLAGS_VISIBLE = 0x01
};

typedef struct NSVGgradientStop {
    unsigned int color;
    float offset;
} NSVGgradientStop;

typedef struct NSVGgradient {
    float xform[6];
    char spread;
    float fx, fy;
    int nstops;
    NSVGgradientStop stops[1];
} NSVGgradient;

typedef struct NSVGpaint {
    signed char type;
    union {
        unsigned int color;
        NSVGgradient* gradient;
    };
} NSVGpaint;

typedef struct NSVGpath
{
    float* pts;					// Cubic bezier points: x0,y0, [cpx1,cpx1,cpx2,cpy2,x1,y1], ...
    int npts;					// Total number of bezier points.
    char closed;				// Flag indicating if shapes should be treated as closed.
    float bounds[4];			// Tight bounding box of the shape [minx,miny,maxx,maxy].
    struct NSVGpath* next;		// Pointer to next path, or NULL if last element.
} NSVGpath;

typedef struct NSVGshape
{
    char id[64];				// Optional 'id' attr of the shape or its group
    NSVGpaint fill;				// Fill paint
    NSVGpaint stroke;			// Stroke paint
    float opacity;				// Opacity of the shape.
    float strokeWidth;			// Stroke width (scaled).
    float strokeDashOffset;		// Stroke dash offset (scaled).
    float strokeDashArray[8];	// Stroke dash array (scaled).
    char strokeDashCount;		// Number of dash values in dash array.
    char strokeLineJoin;		// Stroke join type.
    char strokeLineCap;			// Stroke cap type.
    float miterLimit;			// Miter limit
    char fillRule;				// Fill rule, see NSVGfillRule.
    unsigned char flags;		// Logical or of NSVG_FLAGS_* flags
    float bounds[4];			// Tight bounding box of the shape [minx,miny,maxx,maxy].
    char fillGradient[64];		// Optional 'id' of fill gradient
    char strokeGradient[64];	// Optional 'id' of stroke gradient
    float xform[6];				// Root transformation for fill/stroke gradient
    NSVGpath* paths;			// Linked list of paths in the image.
    struct NSVGshape* next;		// Pointer to next shape, or NULL if last element.
} NSVGshape;

typedef struct NSVGimage
{
    float width;				// Width of the image.
    float height;				// Height of the image.
    NSVGshape* shapes;			// Linked list of shapes in the image.
} NSVGimage;

struct _Constraint {
    int id;
    std::string type;
    std::map<std::string, std::any> data;

    _Constraint() : id(0) {}
    _Constraint(int id, const std::string& type) : id(id), type(type) {}
};

//class NotImplementedException : public std::logic_error
//{
//public:
//    NotImplementedException() : std::logic_error{"Function not yet implemented."} {}
//};

#endif // _CONSTANTS_H
