#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    bool selected[20][20] = {};

    double centerX = 0;
    double centerY = 0;
    double radius = 0;

    bool showCircle = false;

    void fitCircle();
    void resetGrid();
};

#endif