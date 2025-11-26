#ifndef _CNS_H
#define _CNS_H

#include <geometry/_glyph.h>

/**
 * @brief The _Cns class
 * 由TextRenderingBox生成的
 * 内含一个_Glyph数组
 *
 */
class _Cns : public _Vobject
{
public:
    _Cns();

    _Cns(const std::wstring& text, float x, float y, color clr, bool scl);

    virtual ~_Cns() {}

    _Cns* deep_clone() override;

    std::vector<_Glyph*> getGlyphs() {
        return _glyphs;
    }

    void generate_points(const MatrixXd& ps) override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

private:
    // 里面全是中文字符
    std::vector<_Glyph*> _glyphs;
};

#endif // _CNS_H
