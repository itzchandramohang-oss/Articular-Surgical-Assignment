#include "MyCanvas.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace { const int N=20; const float MARGIN=45.0f; }
MyCanvas::MyCanvas() { makeGrid(); }
MyCanvas::~MyCanvas() {}
void MyCanvas::makeGrid() {
    _points.clear();
    _gridW=_width; _gridH=_height;
    const float sx=(_width-2*MARGIN)/(N-1), sy=(_height-2*MARGIN)/(N-1);
    for(int r=0;r<N;++r) for(int c=0;c<N;++c)
        _points.push_back({MARGIN+c*sx,MARGIN+r*sy,false});
}
void MyCanvas::display() {
    if(_gridW!=_width||_gridH!=_height) makeGrid();
    clear();
    for(const auto& p:_points) drawPoint((GLint)p.x,(GLint)p.y,p.selected?40:150,p.selected?90:150,p.selected?220:150);
    if(_dragging) { glLineWidth(3.0f); drawCircle((GLint)_cx,(GLint)_cy,(GLuint)_radius,30,90,230); glLineWidth(1.3f); }
    if(_hasResult) {
        glLineWidth(3.0f);
        drawCircle((GLint)_cx,(GLint)_cy,(GLuint)_radius,30,90,230);
        glLineWidth(1.3f);
        drawCircle((GLint)_cx,(GLint)_cy,(GLuint)_inner,210,50,50);
        drawCircle((GLint)_cx,(GLint)_cy,(GLuint)_outer,210,50,50);
    }
    swapBuffers();
}
void MyCanvas::onMouseButton(int button,int state,int x,int y) {
    if(button==GLUT_LEFT_BUTTON) {
        if(state==GLUT_DOWN) {
            for(auto& p:_points) p.selected=false;
            _hasResult=false; _dragging=true; _cx=(float)x; _cy=(float)y;
            _radius=0;
        } else if(_dragging) {
            _dragging=false; float minR=1e30f,maxR=0; int count=0;
            const float spacing=std::min((_width-2*MARGIN)/(N-1),(_height-2*MARGIN)/(N-1));
            for(auto& p:_points) {
                float d=std::hypot(p.x-_cx,p.y-_cy);
                // Half-cell radial tolerance selects grid points closest to the circumference.
                if(std::fabs(d-_radius)<=spacing*0.5f) { p.selected=true; minR=std::min(minR,d); maxR=std::max(maxR,d); ++count; }
            }
            _hasResult=count>0;
            if(_hasResult) { _inner=minR; _outer=maxR; }
        }
    }
    refresh();
}
void MyCanvas::onMouseMotion(int x,int y) {
    if(_dragging) { _radius=std::hypot((float)x-_cx,(float)y-_cy); refresh(); }
}
void MyCanvas::onKeyboard(unsigned char key,int,int) {
    if(key==27) std::exit(0);
    if(key=='r'||key=='R') { for(auto& p:_points)p.selected=false; _dragging=false;_hasResult=false; }
    refresh();
}
