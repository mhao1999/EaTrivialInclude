#ifndef _CONNECTOR_H
#define _CONNECTOR_H

#include "EaTrivial_global.h"
#include "_vobject.h"

class EATRIVIAL_EXPORT _Connector : public _Vobject
{
public:
    _Connector();

    _Connector(double scale, const MatrixXd& pts, std::vector<_Shape*>& children,
               double lnwidth, PnStyle lntype, color strokecolor, color fillcolor, bool isLine, int id);

    _Connector* deep_clone() override;

    int get_num_curves() override {
        if (_isLine == true) {
            return 1;
        } else {
            return 5;
        }
    }

    MatrixXd get_nth_curve_points(int n) override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

private:
    bool _isLine;
};

#endif // _CONNECTOR_H
