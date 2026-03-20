# nicer

A minimal Win32/OpenGL demoscene shader viewer that renders an animated volumetric fractal in real time.

![demo](demo.png)

## Preview

The shader produces a surreal animated volumetric fractal — a rotating crystalline tower, alien temple, or glowing procedural sculpture suspended in space.

The effect combines:

- **Fractal symmetry** — repeated mirrored folds create a kaleidoscopic 3D structure
- **Volumetric glow** — color is accumulated along the ray, so the object feels luminous and fog-like rather than solid
- **Organic architectural shapes** — the form resembles a hybrid of crystal growth, coral, machinery, and sci-fi architecture
- **Slow spatial rotation** — the whole scene turns over time, giving the impression of a living or breathing object
- **HSV-based iridescent coloring** — colors shift with depth and position, producing dreamy gradients and spectral highlights

## Original GLSL one-liner

```glsl
for(float i,g,e,s;++i<65.;){vec3 p=vec3((FC.xy-.5*r)/r.x*.5+vec2(0,1.3),g-1.);p.zx*=rotate2D(t*.5+1.);s=1.8;for(int i;i++<18;p=vec3(0,4,.7)-abs(abs(p)*e-vec3(2.3,3.98+e*.12,4)))s*=e=5.4/dot(p,p*.5);g+=p.y/s;s=log2(s)+g*g;o.rgb+=.016-hsv(.25/p.y,p.z*.1,s/1e3);}
```

## Requirements

- Windows (Win32 API)
- OpenGL driver with GLSL 1.20 support
- MSVC or MinGW with C++20

## Build

**MSVC (Visual Studio)**

Open `nicer.vcxproj` and build with Release or Debug configuration.

**MinGW / Clang**

```sh
g++ -std=c++20 -O3 -o nicer.exe nicer.cpp -lopengl32 -lgdi32 -luser32
```

## Controls

| Key | Action |
|-----|--------|
| `Esc` | Exit |

The window is resizable — the shader adapts to the current resolution automatically.

## Project structure

```
nicer/
??? nicer.cpp          # Full source: Win32 window, OpenGL setup, GLSL shaders
??? nicer.vcxproj      # Visual Studio project file
??? README.md
```

## Credits

Ported to C++ by [@bytecodevm](https://github.com/oxfemale) — 2026
