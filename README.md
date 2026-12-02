# Rubik’s Cube Using Only Cubes

A C++ OpenGL/GLUT graphics lab project. Three nested loops place 27 small cubes in a 3×3×3 grid using `glTranslatef`. Each small cube is drawn with six quad faces. The six outer sides are green (front), blue (back), red (right), orange (left), white (top), and yellow (bottom). Inward-facing sides are dark.

## Keyboard controls

Click the GLUT window to give it keyboard focus.

| Action | Positive direction | Negative direction |
| --- | --- | --- |
| Rotate around X | `A` | `B` |
| Rotate around Y | `C` | `D` |
| Rotate around Z | `E` | `F` |
| Move along X | `G` (right) | `H` (left) |
| Move along Y | `I` (up) | `J` (down) |
| Move along Z | `K` (closer) | `L` (farther) |
| Scale | `+` or `=` (zoom in) | `-` (zoom out) |

Press `R` to reset the view or `Q` / `Esc` to exit. The controls transform the entire cube around its center.

## Build and run

### Windows with Code::Blocks or MinGW

Add `rubiks_cube.cpp` to a C++ project. Configure the FreeGLUT include and library paths as in `Graphics-lab`, then link `freeglut` and `opengl32`. For a MinGW setup with FreeGLUT on its search paths, run:

```powershell
g++ -std=c++11 rubiks_cube.cpp -o rubiks_cube.exe -lfreeglut -lopengl32
.\rubiks_cube.exe
```

For a shared FreeGLUT build, put `freeglut.dll` beside the executable or on `PATH`. Use a FreeGLUT build that matches your compiler architecture. If your lab setup uses original GLUT, link `glut32` and use its matching DLL.

### Debian or Ubuntu

```sh
sudo apt install g++ freeglut3-dev
g++ -std=c++11 rubiks_cube.cpp -o rubiks_cube -lglut -lGL
./rubiks_cube
```
