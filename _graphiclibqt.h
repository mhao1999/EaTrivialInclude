#ifndef FONT_QT_H
#define FONT_QT_H

#include "EaTrivial_global.h"
#include "_graphicslib.h"
#include "common.h"
#include <qfont.h>

// remove a null byte off end of QString
QString EATRIVIAL_EXPORT wstring_to_QString(const std::wstring& ws);

class EATRIVIAL_EXPORT Font_qt : public Font {
private:
  QFont _font;
  static QMap<QString, QString> _loaded_families;

public:
  Font_qt(const std::string& family = "", int style = PLAIN, float size = 0.5f);
  Font_qt(const std::string& file, float size);
  std::string getFamily() const;
  int getStyle() const;
  QFont getQFont() const;
  void setQFont(const QFont& font) {
      _font = font;
  }

  virtual float getSize() const override;

  virtual tex::sptr<Font> deriveFont(int style) const override;

  virtual bool operator==(const Font& f) const override;

  virtual bool operator!=(const Font& f) const override;

  virtual ~Font_qt() {};

  /**
   * Create font from file
   *
   * @param file
   *      the path of the font file
   * @param size
   *      required font size
   */
  static Font* create(const std::string& file, float size);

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
  static std::shared_ptr<Font> _create(const std::string& name, int style, float size);


};

class EATRIVIAL_EXPORT TextLayout_qt : public TextLayout {
private:
  QFont _font;
  QString _text;
  double _x, _y;

public:
  TextLayout_qt(double x, double y, const std::wstring& src, const tex::sptr<Font_qt>& font);

  virtual void getBounds(_out_ Rect& r) override;

  void setPos(double x, double y) override;
  virtual std::wstring getText() override {
      return _text.toStdWString();
  }

  QFont& getQFont() { return this->_font; }

  QString& getQString() { return this->_text; }

  void createShape(int slideIdx, std::vector<_Shape*>& shps, bool useScolorAsFcolor) override;

  virtual void draw(Graphics2D& g2, float x, float y, DrawPars par) override;

  virtual void draw(Graphics2D& g2, float x, float y, TxtStyle ts, DrawPars par) override;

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
  static std::shared_ptr<TextLayout> create(double x, double y, const std::wstring& src, const std::shared_ptr<Font>& font);

};

#endif // FONT_QT_H
