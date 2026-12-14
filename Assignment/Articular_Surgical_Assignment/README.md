# Articular Surgical — C++ Software Engineer Assignment

This package contains implementations of both mandatory assignment problems, based on the supplied Visual Studio starter project.

## Projects

- `Problem1_CircleRasterization`: drag with the left mouse button to define a circle. On release, grid points within half a grid spacing of the circumference are highlighted. The blue circle is the requested circle; red circles show the minimum and maximum radii of selected points. Press `R` to reset and `Esc` to exit.
- `Problem2_BestFitCircle`: click a grid point to toggle selection. Press `G` to calculate and show the least-squares circle; press `C` to clear; press `Esc` to exit.

## Build and run on a Mac

The assignment starter was made for Windows Visual Studio. This package now also includes Mac-compatible GLUT headers and a `Makefile` for each problem. On a Mac, extract the ZIP, open the extracted `Articulus_Submission` folder in VS Code, then use **Terminal → New Terminal**. In the terminal, enter the program folder and build/run it:

```sh
cd Problem1_CircleRasterization
make
./CircleRasterization
```

For the second program, open another terminal and run:

```sh
cd Problem2_BestFitCircle
make
./BestFitCircle
```

If `make` is unavailable, install Apple's Command Line Tools by entering `xcode-select --install` in Terminal and following the prompt. Mac's system OpenGL/GLUT prints deprecation warnings; these are expected for this legacy assignment framework.

The original Visual Studio solution files are retained in each folder for Windows users. They use the provided GLUT 3.2 files and target the Visual Studio 2013 toolset; a newer Visual Studio may require retargeting.

## Algorithms

### Circle rasterization

The grid is generated as 20 evenly spaced rows and columns, independent of the dragged circle center. During dragging, the radius is the Euclidean distance from the original mouse-down location. For each grid point, compute the absolute difference between its center distance and the requested radius. A point is selected when this difference is no greater than half the smaller grid spacing. The selected points' minimum and maximum center distances form the inner and outer boundary radii.

### Best-fit circle

For selected points `(x,y)`, solve the algebraic least-squares model `x²+y² + A·x + B·y + C = 0`. Accumulate the 3×3 normal equations in one pass, then solve them by Gaussian elimination with partial pivoting. The center is `(-A/2,-B/2)` and radius is `sqrt((A²+B²)/4-C)`. Fewer than three points, a singular system, or a non-positive radius produces no circle.

## Notes

The optional ellipse task is not included; the two required problems take priority. The provided starter uses legacy GLUT and this package has not been built on Windows in this environment. Please run a clean build and capture screenshots on the target Windows setup before submitting. Add your name and any requested contact details before submission.
