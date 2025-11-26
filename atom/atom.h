#ifndef ATOM_H_INCLUDED
#define ATOM_H_INCLUDED

#undef DEBUG

#include "EaTrivial_global.h"
#include "common.h"
#include "_graphicslib.h"
#include "geometry/_glyph.h"
#include "geometry/_Movable.h"
//#include "main/_session.h"

#include <list>

namespace tex {

enum _BType {
    B_NO = -1,  //
    B_KG = 0,
    B_HORIZON = 1,
    B_CHAR = 2
};

class TeXEnvironment;
class Box;
class RowAtom;

/**
 * An abstract superclass for all logical mathematical constructions that can be
 * a part of a TeXFormula. All subclasses must implement the abstract
 * Atom#createBox(TeXEnvironment) method that transforms this logical unit
 * into a concrete box (that can be painted). They also must define their type,
 * used for determining what glue to use between adjacent atoms in a
 * "row construction". That can be one single type by assigning one of the type
 * constants to the #_type field. But they can also be defined as having
 * two types: a "left type" and a "right type". This can be done by implementing
 * the methods Atom#getLeftType() and Atom#getRightType(). The left type
 * will then be used for determining the glue between this atom and the previous
 * one (in a row, if any) and the right type for the glue between this atom and
 * the following one (in a row, if any).
 *
 */
class EATRIVIAL_EXPORT Atom : public std::enable_shared_from_this<Atom> {
public:
  /**
   * The type of the atom (default value: ordinary atom) @see TeXConstants
   */
  int _type;
  /**
   * The limits type of the atom (default value: nolimits) @see TeXConstants
   */
  int _typelimits;
  /**
   * The alignment type of the atom (default value: none) @see TeXConstants
   */
  int _alignment;

  /**
   * check if this atom is selected or not
   */
  bool _selected = false;

  int _ltx = 0;  // _pos value when parsing latex string of TeXParser

  color _fg; // foreground color

  int _rowatom_id;

  std::wstring _ltx_str; // latex string e.g. x^2

  Atom()
      : _type(TYPE_ORDINARY),
        _typelimits(SCRIPT_NOLIMITS),
        _alignment(-1),
        _rowatom_id(-1){}

  color getFg() const { return _fg; }

  const std::wstring& latex() const { return _ltx_str; }

  void setFg(color c) { this->_fg = c; }

  void setRowAtomId(int id) { _rowatom_id = id; }

  bool selected() const { return this->_selected; }

  void select(bool select = true) { this->_selected = select; }

  // sptr<Atom>& getRowAtom() { return _rowatom; }
  int getRowAtomId() const { return _rowatom_id; }

  virtual sptr<Atom> getCA() { return shared_from_this(); }

  /**
   * Get the type of the leftermost child atom. Most atoms have no child
   * atoms, so the "left type" and the "right type" are the same: the atom's
   * type. This also is the default implementation. But Some atoms are
   * composed of child atoms put one after another in a horizontal row. These
   * atoms must override this method.
   *
   * @return the type of the leftermost child atom
   */
  virtual int getLeftType() const { return _type; }

  /**
   * Get the type of the rightermost child atom. Most atoms have no child
   * atoms, so the "left type" and the "right type" are the same: the atom's
   * type. This also is the default implementation. But Some atoms are
   * composed of child atoms put one after another in a horizontal row. These
   * atoms must override this method.
   *
   * @return the type of the rightermost child atom
   */
  virtual int getRightType() const { return _type; }

  /**
   * Convert this atom into a {@link Box}, using properties set by "parent"
   * atoms, like the TeX style, the last used font, color settings, ...
   *
   * @param env
   *      the current environment settings
   * @return the resulting box.
   */
  virtual sptr<Box> createBox(_out_ TeXEnvironment& env) = 0;

  /**
   * Shallow clone a atom from this atom.
   */
  virtual sptr<Atom> clone() const = 0;

  virtual sptr<Atom> deepClone() const = 0;

  virtual void serialize(tinyxml2::XMLElement* parent, tinyxml2::XMLDocument& doc) const {

  }

  static std::shared_ptr<Atom> deserialize(tinyxml2::XMLElement* element);

  virtual ~Atom() {}

#ifndef __decl_clone
#define __decl_clone(type) \
  virtual sptr<Atom> clone() const override { return sptr<Atom>(new type(*this)); }
#endif

#ifndef __decl_dpclone
#define __decl_dpclone(type) \
  virtual sptr<Atom> deepClone() const override { return sptr<Atom>(new type(*this)); }
#endif
};

/**
 * An abstract graphical representation of a formula, that can be painted. All
 * characters, font sizes, positions are fixed. Only special Glue boxes could
 * possibly stretch or shrink. A box has 3 dimensions (width, height and depth),
 * can be composed of other child boxes that can possibly be shifted (up, down,
 * left or right). Child boxes can also be positioned outside their parent's box
 * (defined by it's dimensions).
 * @par
 * Subclasses must implement the abstract
 * Box#draw(Graphics2D, float, float) method (that paints the box). <b>
 * This implementation must start with calling the method
 * Box#startDraw(Graphics2D, float, float) and end with calling the method
 * Box#endDraw(Graphics2D)} to set and restore the colors that must be used
 * for painting the box and to draw the background.</b> They must also implement
 * the abstract Box#getLastFontId() method (the last font that will be used later
 * when this box will be painted).
 */
class EATRIVIAL_EXPORT Box : public std::enable_shared_from_this<Box>, public _Movable {
protected:
  /**
   * the color previously used
   */
  color _prevColor;

  Matrix<double, 3, 1, Eigen::DontAlign> lcursor;
  Matrix<double, 3, 1, Eigen::DontAlign> ccursor;

  float _textSize; // from TeXRender
  int _fontSize; // 16, 22, 28, from TeXRender

//  sptr<Atom> _atom;// = sptr<Atom>(nullptr);

  /**
   * Stores the old color setting, draws the background of the box (if any)
   * and sets the foreground color (if any).
   *
   * @param g2
   *            the graphics (2D) context
   * @param x
   *            the x-coordinate
   * @param y
   *            the y-coordinate
   */
  void startDraw(Graphics2D& g2, float x,
                 float y, DrawPars par = DrawPars::NOPAR) {
    // old color
    _prevColor = g2.getColor();

    if (_selected == true) {
        g2.setColor(white);
        // g2.fillRect(x, y - _height, _width, _height + _depth);
        g2.fillRect(x, y - _depth, _width, _height + _depth);

        g2.setColor(black);
    }
    else {

        if (!istrans(_background)) {
          g2.setColor(_background);
          // g2.fillRect(x, y - _height, _width, _height + _depth);
          g2.fillRect(x, y - _depth, _width, _height + _depth);
        }

        if (!istrans(_foreground)) {
          g2.setColor(_foreground);
        } else {
          g2.setColor(_prevColor);
        }
    }
    if (par == DrawPars::DRAW_BOX) drawDebug(g2, x, y, par);
  }

  public:
  void drawBox(Graphics2D& g2, double x, double y, double scl, color clr) {
      g2.save();
      g2.setPenOnFly(clr, 1);
      if (_width < 0) {
          x += _width;
          _width = -_width;
      }

      g2.translate(x, y);
      g2.scale(scl, scl);
      g2.drawRect(0, 0-_depth, _width, _height + _depth);
      g2.scale(1/scl, 1/scl);
      g2.translate(-x, -y);
  }
  protected:
  void drawDebug(Graphics2D& g2, float x, float y,
                 DrawPars par = DrawPars::NOPAR, bool showDepth = true) {
    if (par != DrawPars::DRAW_BOX) return;
    g2.save();
    g2.setPenOnFly(grey, 1);
//    const Stroke& st = g2.getStroke();
//    Stroke s(abs(1.f / g2.sx()), CAP_BUTT, JOIN_MITER);
//    g2.setStroke(s);
    if (_width < 0) {
      x += _width;
      _width = -_width;
    }
    // draw box outline
//    g2.drawRect(x, y - _height, _width, _height + _depth);
    g2.drawRect(x, y - _depth, _width, _height + _depth);
    // draw depth
//    if (showDepth) {
//      color c = g2.getColor();
//      g2.setColor(RED);
//      if (_depth > 0) {
//        g2.fillRect(x, y, _width, _depth);
//        g2.setColor(c);
//        g2.drawRect(x, y, _width, _depth);
//      } else if (_depth < 0) {
//        g2.fillRect(x, y + _depth, _width, -_depth);
//        g2.setColor(c);
//        g2.drawRect(x, y + _depth, _width, -_depth);
//      } else {
//        g2.setColor(c);
//      }
//    }
//    g2.setStroke(st);
    g2.restore();
  }

  /**
   * Restores the previous graphic context setting.
   *
   * @param g2
   *            the graphics (2D) context
   */
  void endDraw(Graphics2D& g2) { g2.setColor(_prevColor); }

  /**
   * Initialize box with default options
   */
  void init() {
    _foreground = trans;
    _background = trans;
    _prevColor = trans;
    _width = _height = _depth = _shift = 0;
    _r = _l = _u = _d = _last = _p = NULL;
//    _type = B_NO;
    shouldHidden = false;
  }

  void setFontSize(float textSize, int fontSize) {
      _textSize = textSize;
      _fontSize = fontSize;
  }

public:
  virtual double x() override {
      return _x;
  }

  void changeType(int tp) override {
      return;
  }

  virtual double y() override {
      return _y - _depth;
  }

  virtual double angle() override {
      return 0.0;
  }

  virtual double x1() override {
      return _x + _width;
  }

  virtual double y1() override {
      return _y + _height;
  }

  virtual double w() override {
      return _width;
  }

  virtual double h() override {
      return _height + _depth;
  }

  virtual double d() override {
      return _depth;
  }

  virtual int layer() const override { return 0; }
  virtual void setLayer(int layer) {}

public:

  std::weak_ptr<tex::Atom> _watm;
  Box* _p; // parent
  Box* _r; // right
  Box* _l; // left
  Box* _u; // up
  Box* _d; // down
  Box* _last; // last box which can be navigate using <-- and -->

  static int g_bid;
  // in some circumstance, not display this box
  bool shouldHidden;

  bool _selected = false; // 选中的时候，反白显示
  bool _fromSymbol = false; // 用LLM比对公式的时候用

  static bool DBUG;

  /**
   * The foreground color of the whole box. Child boxes can override this
   * color. If it's transparent and it has a parent box, the foreground color of the
   * parent will be used. If it has no parent, the foreground color of the
   * component on which it will be painted, will be used.
   */
  color _foreground;

  /**
   * The background color of the whole box. Child boxes can paint a background
   * on top of this background. If it's transparent, no background will be painted.
   */
  color _background;

  /**
   * The width of this box, i.e. the value that will be used for further
   * calculations.
   */
  float _width;

  /**
   * The height of this box, i.e. the value that will be used for further
   * calculations.
   */
  float _height;

  // int _bid; // box id

  /**
   * @brief _x
   */
  float _x;

  /**
   * @brief _y
   */
  float _y;

  /**
   * The depth of this box, i.e. the value that will be used for further
   * calculations.
   */
  float _depth;

  /**
    * The shift amount: the meaning depends on the particular kind of box (up,
    * down, left, right)
    */
  float _shift;

  /**
   * The box type (default = -1, no type)
   */
  int _type;

  /**
   * Children of this box
   */
  std::vector<sptr<Box>> _children;

  std::wstring _ltx_str; // latex string get from remote llm

  _Glyph* _glyph = nullptr;

  /**
   * Create a new box with default options
   */
  Box() { init();
      // _bid = ++g_bid;
  }

  Box(float Left, float Top, float Width, float Height) noexcept :
      _x(Left), _y(Top), _width(Width), _height(Height)
  {
    // _bid = ++g_bid;
    _r = _l = _u = _d = _last = _p = NULL;
  }

  Box(const Box& bx);

  /**
   * Create a new box with given foreground and background
   */
  Box(color fg, color bg) {
    init();
    _background = bg;
    _foreground = fg;
    // _bid = ++g_bid;
  }

  // CharBox这些是实体的，其它的比如StrutBox是虚的，显示不出来
  virtual bool isSolid() { return false; }

  void setLatex(const std::wstring& str) { _ltx_str = str; }
  std::wstring latex() const { return this->_ltx_str; }

  _Glyph* glyph() { return _glyph; }

  bool selected() const { return this->_selected; }

  void deselect() { select(false); }

  void select(bool select = true) { this->_selected = select; }

  virtual _Vobject* createShape(bool scale) {
      return nullptr;
  }

  virtual void beginDrag(double x, double y) override {
      lcursor = Vector3d(x, y, 0.0);
      ccursor = Vector3d(x, y, 0.0);
  }

  virtual void calcBBox() override {
      // because of contains already here
      // no reason to define this function
  }

  static EaBBox calcBBox(double scl, const std::vector<sptr<Box>>& boxes);
  static EaBBox calcBBox(double scl, const std::list<sptr<Box>>& boxes);

  virtual EaBBox computeAABB() override {
      return EaBBox();
  }

  virtual bool isPointInRotatedBox(double x, double y) override {
      return contains(x, y);
  }

  virtual void changeColor(int clr) override {
      unsigned int clr_tmp = clr;
      if (color_a(clr_tmp) == 0) clr_tmp = clr_tmp | 0xff000000;
      this->_foreground = clr_tmp;
  }

  virtual void changeFColor(int clr) override {

  }

  virtual bool created() override { return true; }

  virtual _Movable* deepClone() override {
      return nullptr;
  }

  virtual std::shared_ptr<Box> deepCloneSptr() {
      return NULL;
  }

  Box* rightVisibleChild();

  virtual bool navigatable() { return false; }

  virtual Vector3d getLocation() const override {
      // possibly Vector3d(_x, _y - _height, 0.0)
      return Vector3d(_x, _y, 0.0);
  }

  virtual Vector3d pos() const override {
      // possibly Vector3d(_x, _y - _height, 0.0)
      return Vector3d(_x, _y, 0.0);
  }

  virtual int getMathType() const override {
      // 不知道有沒有問題
      // 非常容易出错，难记忆
      return 36; // EaMathType::GEO_GLYPH
  }

  virtual int getNumId() const override {
      return -1;
  }

  virtual bool is_valid() override { return true; }

  virtual void move_to(const Eigen::Vector3d& point_or_mobject,
               const Eigen::Vector3d& aligned_edge = Eigen::Vector3d(0.0, 0.0, 0.0),
               const Eigen::Vector3d& coor_mask = Eigen::Vector3d(1.0, 1.0, 1.0)) override {

  }

  virtual bool onPress(double x, double y) override {
    return true;
  }

  virtual bool onMove(double x, double y) override {
    return true;
  }

  bool drag(double x, double y) { return true; }

  virtual bool onDrag(double x, double y) override;

  virtual bool onDragDirect(double x, double y) override;

  virtual void onRelease(double x, double y) override {

  }

  virtual void rotate(double angle,
                      const Vector3d& axis,
                      bool clockwise) override {

  }

  virtual void scale(double scale_factor) override {

  }

  double getScale() const override {
      return 1.0;
  }

  void setScale(double s) override {

  }

  void hide()
  {
      this->shouldHidden = true;
  }

  constexpr float getRight() const noexcept
  {
      return _x + _width;
  }

  EaBBox getBBox() override {
//      return EaBBox(_x, _y - _height, _width, _height);
      return EaBBox(_x, _y - _depth, _width, _height + _depth, _depth);
  }

  constexpr float getBottom() const noexcept
  {
      return _y + _height;
  }

  constexpr bool contains(const Box& box) const noexcept
  {
      return _x <= box._x && box.getRight() <= getRight() &&
          _y <= box._y && box.getBottom() <= getBottom();
  }

  constexpr bool contains(double x, double y) const noexcept
  {
      return x >= _x && x <= getRight() &&
              y >= _y - _height && y <= _y;
  }

  virtual bool contains(double x, double y) override;// {
//      return x >= _x && x <= getRight() &&
//              y >= _y - _depth && y <= _y + _height;
//  }

  /**
     * Matches a target substring against the LaTeX structure of this box.
     * If a match is found, `matchingChars` contains the corresponding `CharBox` objects,
     * and `remainingChars` contains the rest.
     */
  virtual bool findSubstrings(
      bool direct_copy,
      const std::wstring& target,
      std::vector<std::shared_ptr<Box>>& matchingChars,
      std::vector<std::shared_ptr<Box>>& remainingChars) const;

  // 只要不是下属情形，都返回true
  // 1. 左边大于盒子右边
  // 2. 右边小于盒子的左边
  // 3. 上边大于盒子的底边
  // 4. 底边小于盒子的上边
  constexpr bool intersects(const Box& box) const noexcept
  {
      return !(_x >= box.getRight() || getRight() <= box._x ||
          _y >= box.getBottom() || getBottom() <= box._y);
  }

  /**
   * Append the given box at the end of the list of child boxes.
   *
   * @param b
   *      the box to be inserted
   */
  virtual void add(const sptr<Box>& b) {
    _children.push_back(b);
  }

  void adjustRelation(const sptr<Box>& b) {
      b->_p = this;
      // process _r, _l, left and right link
      if (_last != NULL) {

          if (b->navigatable() == true) {
              b->_l = _last;
              _last->_r = b.get();
              _last = b.get();
          }
      } else {
          if (b->navigatable() == true) {
              b->_l = this; // if the first, then point to the parent
              _last = b.get();
          }
      }
  }

  /**
   * Inserts the given box at the given position in the list of child boxes.
   *
   * @param pos
   *      the position at which to insert the given box
   * @param b
   *      the box to be inserted
   */
  virtual void add(int pos, const sptr<Box>& b) {
    _children.insert(_children.begin() + pos, b);
  }

  /**
   * Transform the width of box to negative
   */
  inline void negWidth() { _width = -_width; }

  void drawSelection(Graphics2D& g2) {
      const Stroke& st = g2.getStroke();
      const color& clr = g2.getColor();
      Stroke s(abs(1.f / g2.sx()), CAP_BUTT, JOIN_MITER);
      g2.setStroke(s);
      if (_width < 0) {
        return;
      }
      color c = g2.getColor();
      g2.setColor(0x880000ff);
      g2.fillRect(_x, _y - _height, _width, _height);
      g2.setColor(0x00000000);
      // draw box outline
      g2.drawRect(_x, _y - _height, _width, _height);
      g2.setColor(clr);
      g2.setStroke(st);
  }

  /**
   * Paints this box at the given coordinates using the given 2D graphics
   * context.
   *
   * @param g2
   *      the graphics (2D) context to use for painting
   * @param x
   *      the x-coordinate
   * @param y
   *      the y-coordinate
   */
  virtual void onDraw(Graphics2D& g2, float x, float y, DrawPars par, bool isStart) override { }

  virtual void onDraw(Graphics2D& g2, double scale) override {}

  virtual void draw(const Graphics2D& graph, DrawPars par, bool isStart) override;

  /**
   * @brief setPos add to rtree after position has
   * been defined
   * @param x
   * @param y
   * @param rid, render id, id
   */
  virtual void setPos(float x, float y, int rid, double fontScale, std::vector<_Glyph*>& boxes, bool anim);

  virtual void applyFunc(void (Box::*func)());

  virtual void serialize(tex::tinyxml2::XMLDocument& doc, tex::tinyxml2::XMLElement *parent) const override {

  }

  static sptr<Box> deserialize(const tex::tinyxml2::XMLElement *element) {
      return nullptr;
  }

  virtual void getBoxes(std::vector<sptr<Box>>& boxes, float textSize, int fontSize);

  /**
   * @brief getBoxes
   * get all CharBox, Cns, HorizontalRule, etc
   * @param boxes
   */
  virtual void getBoxes(std::vector<_Movable*>& boxes, float textSize, int fontSize);

  /**
   * Get the id of the last font that will be used later when this box is to be
   * painted.
   *
   * @return the id of the last font that will be used later.
   */
  virtual int getLastFontId() { return -1; };

  /**
   * Get child boxes of this box, modification on the returned value by this function
   * will not effect this box's children
   */
  virtual std::vector<sptr<Box>> getChildren() const {
    return _children;
  }

  bool hasChildren() const {
      return _children.size() > 0;
  }

  sptr<Atom> getAtom();

  sptr<RowAtom> getRowAtom();

  void setAtom(sptr<Atom> atm);

  virtual ~Box();
};

}  // namespace tex

#endif  // ATOM_H_INCLUDED
