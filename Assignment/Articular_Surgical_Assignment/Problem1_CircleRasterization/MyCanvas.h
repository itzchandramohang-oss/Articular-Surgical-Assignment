#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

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
    struct Point { float x, y; bool selected; };
    std::vector<Point> _points;
    bool _dragging = false, _hasResult = false;
    float _cx = 0, _cy = 0, _radius = 0, _inner = 0, _outer = 0;
    GLuint _gridW=0,_gridH=0;
    void makeGrid();
};

#endif // MyCanvas_h
