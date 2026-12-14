CXX = clang++
CXXFLAGS = -std=c++11 -Wall -Wextra
FRAMEWORKS = -framework GLUT -framework OpenGL
SOURCES = main.cpp Canvas.cpp MyCanvas.cpp

all: CircleRasterization

CircleRasterization: $(SOURCES) Canvas.h MyCanvas.h glut.h
	$(CXX) $(CXXFLAGS) $(SOURCES) $(FRAMEWORKS) -o $@

clean:
	rm -f CircleRasterization
