#include "MyCanvas.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace { const int N=20; const float MARGIN=45.0f; }
MyCanvas::MyCanvas(){ makeGrid(); }
MyCanvas::~MyCanvas(){}
void MyCanvas::makeGrid(){
 _gridW=_width;_gridH=_height;
 _points.clear(); float sx=(_width-2*MARGIN)/(N-1),sy=(_height-2*MARGIN)/(N-1);
 for(int r=0;r<N;++r)for(int c=0;c<N;++c)_points.push_back({MARGIN+c*sx,MARGIN+r*sy,false});
}
void MyCanvas::display(){
 if(_gridW!=_width||_gridH!=_height)makeGrid();
 clear(); for(const auto&p:_points)drawPoint((GLint)p.x,(GLint)p.y,p.selected?35:150,p.selected?95:150,p.selected?225:150);
 if(_hasCircle)drawCircle((GLint)_cx,(GLint)_cy,(GLuint)_radius,210,45,45); swapBuffers();
}
void MyCanvas::onMouseButton(int button,int state,int x,int y){
 if(button==GLUT_LEFT_BUTTON&&state==GLUT_DOWN){
   const float sx=(_width-2*MARGIN)/(N-1),sy=(_height-2*MARGIN)/(N-1);
   float best=1e30f; int at=-1;
   for(size_t i=0;i<_points.size();++i){float dx=_points[i].x-x,dy=_points[i].y-y,d=dx*dx+dy*dy;if(d<best){best=d;at=(int)i;}}
   if(at>=0&&best<=std::max(sx,sy)*std::max(sx,sy)*0.25f){_points[at].selected=!_points[at].selected;_hasCircle=false;}
 }
 refresh();
}
void MyCanvas::onMouseMotion(int,int){}
void MyCanvas::onKeyboard(unsigned char key,int,int){
 if(key==27)std::exit(0);
 if(key=='c'||key=='C'){for(auto&p:_points)p.selected=false;_hasCircle=false;}
 if(key=='g'||key=='G'){
   // Algebraic least squares: x^2+y^2+A*x+B*y+C=0.
   double a[3][4]={{0}};int n=0;
   for(const auto&p:_points)if(p.selected){double x=p.x,y=p.y,z=-(x*x+y*y),v[3]={x,y,1};++n;
     for(int i=0;i<3;++i){for(int j=0;j<3;++j)a[i][j]+=v[i]*v[j];a[i][3]+=v[i]*z;}}
   _hasCircle=false;
   if(n>=3){bool ok=true;
     for(int col=0;col<3;++col){int pivot=col;for(int r=col+1;r<3;++r)if(std::fabs(a[r][col])>std::fabs(a[pivot][col]))pivot=r;
       if(std::fabs(a[pivot][col])<1e-10){ok=false;break;} for(int j=col;j<4;++j)std::swap(a[col][j],a[pivot][j]);
       double d=a[col][col];for(int j=col;j<4;++j)a[col][j]/=d;
       for(int r=0;r<3;++r)if(r!=col){double f=a[r][col];for(int j=col;j<4;++j)a[r][j]-=f*a[col][j];}}
     if(ok){double A=a[0][3],B=a[1][3],C=a[2][3],r2=(A*A+B*B)*0.25-C;
       if(r2>0){_cx=(float)(-A*0.5);_cy=(float)(-B*0.5);_radius=(float)std::sqrt(r2);_hasCircle=true;}}
   }
 }
 refresh();
}
