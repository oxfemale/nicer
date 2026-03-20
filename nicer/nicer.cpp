/*
* Nicer demo #2578
* 
* The shader produces a **surreal animated volumetric fractal** that looks like a rotating crystalline tower, alien temple, or glowing procedural sculpture suspended in space.
*
* Visually, the effect combines:
*
* **Fractal symmetry** — repeated mirrored folds create a kaleidoscopic 3D structure.
* **Volumetric glow** — color is accumulated along the ray, so the object feels luminous and fog-like rather than solid.
* **Organic architectural shapes** — the form resembles a hybrid of crystal growth, coral, machinery, and sci-fi architecture.
* **Slow spatial rotation** — the whole scene turns over time, giving the impression of a living or breathing object.
* **HSV-based iridescent coloring** — the colors shift with depth and position, producing dreamy gradients and spectral highlights.
*
* Overall, the result is a **demoscene-style abstract visual**: a glowing, rotating, mathematically generated 3D formation with strong symmetry, depth, and an ethereal sci-fi atmosphere.
*
* 
* GLSL for(float i,g,e,s;++i<65.;){vec3 p=vec3((FC.xy-.5*r)/r.x*.5+vec2(0,1.3),g-1.);p.zx*=rotate2D(t*.5+1.);s=1.8;for(int i;i++<18;p=vec3(0,4,.7)-abs(abs(p)*e-vec3(2.3,3.98+e*.12,4)))s*=e=5.4/dot(p,p*.5);g+=p.y/s;s=log2(s)+g*g;o.rgb+=.016-hsv(.25/p.y,p.z*.1,s/1e3);}
* 
* cpp -std=c++20 -O3 -o nicer.exe nicer.cpp -lopengl32 -lgdi32 -luser32
* 
* Ported to C++ by @bytecodevm / https://github.com/oxfemale 2026 
* 
*/
#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <gl/GL.h>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <chrono>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

#ifndef GL_FRAGMENT_SHADER
#define GL_FRAGMENT_SHADER 0x8B30
#endif
#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#endif
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif
#ifndef GL_LINK_STATUS
#define GL_LINK_STATUS 0x8B82
#endif
#ifndef GL_INFO_LOG_LENGTH
#define GL_INFO_LOG_LENGTH 0x8B84
#endif
#ifndef GL_ARRAY_BUFFER
#define GL_ARRAY_BUFFER 0x8892
#endif
#ifndef GL_STATIC_DRAW
#define GL_STATIC_DRAW 0x88E4
#endif
#ifndef GL_FLOAT
#define GL_FLOAT 0x1406
#endif
#ifndef GL_FALSE
#define GL_FALSE 0
#endif
#ifndef GL_TRIANGLES
#define GL_TRIANGLES 0x0004
#endif

typedef char GLchar;
typedef ptrdiff_t GLsizeiptr;

typedef GLuint  (WINAPI * PFNGLCREATESHADERPROC)           (GLenum type);
typedef void    (WINAPI * PFNGLSHADERSOURCEPROC)            (GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
typedef void    (WINAPI * PFNGLCOMPILESHADERPROC)           (GLuint shader);
typedef void    (WINAPI * PFNGLGETSHADERIVPROC)             (GLuint shader, GLenum pname, GLint* params);
typedef void    (WINAPI * PFNGLGETSHADERINFOLOGPROC)        (GLuint shader, GLsizei maxLength, GLsizei* length, GLchar* infoLog);
typedef GLuint  (WINAPI * PFNGLCREATEPROGRAMPROC)           (void);
typedef void    (WINAPI * PFNGATTACHSHADERPROC)             (GLuint program, GLuint shader);
typedef void    (WINAPI * PFNGLLINKPROGRAMPROC)             (GLuint program);
typedef void    (WINAPI * PFNGLGETPROGRAMIVPROC)            (GLuint program, GLenum pname, GLint* params);
typedef void    (WINAPI * PFNGLGETPROGRAMINFOLOGPROC)       (GLuint program, GLsizei maxLength, GLsizei* length, GLchar* infoLog);
typedef void    (WINAPI * PFNGLUSEPROGRAMPROC)              (GLuint program);
typedef void    (WINAPI * PFNGLDELETESHADERPROC)            (GLuint shader);
typedef void    (WINAPI * PFNGLDELETEPROGRAMPROC)           (GLuint program);
typedef GLint   (WINAPI * PFNGLGETUNIFORMLOCATIONPROC)      (GLuint program, const GLchar* name);
typedef void    (WINAPI * PFNGLUNIFORM1FPROC)               (GLint location, GLfloat v0);
typedef void    (WINAPI * PFNGLUNIFORM2FPROC)               (GLint location, GLfloat v0, GLfloat v1);
typedef void    (WINAPI * PFNGLGENBUFFERSPROC)              (GLsizei n, GLuint* buffers);
typedef void    (WINAPI * PFNGLBINDBUFFERPROC)              (GLenum target, GLuint buffer);
typedef void    (WINAPI * PFNGLBUFFERDATAPROC)              (GLenum target, GLsizeiptr size, const void* data, GLenum usage);
typedef GLint   (WINAPI * PFNGLGETATTRIBLOCATIONPROC)       (GLuint program, const GLchar* name);
typedef void    (WINAPI * PFNGLENABLEVERTEXATTRIBARRAYPROC) (GLuint index);
typedef void    (WINAPI * PFNGLVERTEXATTRIBPOINTERPROC)     (GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer);

static PFNGLCREATESHADERPROC            pglCreateShader = nullptr;
static PFNGLSHADERSOURCEPROC            pglShaderSource = nullptr;
static PFNGLCOMPILESHADERPROC           pglCompileShader = nullptr;
static PFNGLGETSHADERIVPROC             pglGetShaderiv = nullptr;
static PFNGLGETSHADERINFOLOGPROC        pglGetShaderInfoLog = nullptr;
static PFNGLCREATEPROGRAMPROC           pglCreateProgram = nullptr;
static PFNGATTACHSHADERPROC             pglAttachShader = nullptr;
static PFNGLLINKPROGRAMPROC             pglLinkProgram = nullptr;
static PFNGLGETPROGRAMIVPROC            pglGetProgramiv = nullptr;
static PFNGLGETPROGRAMINFOLOGPROC       pglGetProgramInfoLog = nullptr;
static PFNGLUSEPROGRAMPROC              pglUseProgram = nullptr;
static PFNGLDELETESHADERPROC            pglDeleteShader = nullptr;
static PFNGLDELETEPROGRAMPROC           pglDeleteProgram = nullptr;
static PFNGLGETUNIFORMLOCATIONPROC      pglGetUniformLocation = nullptr;
static PFNGLUNIFORM1FPROC               pglUniform1f = nullptr;
static PFNGLUNIFORM2FPROC               pglUniform2f = nullptr;
static PFNGLGENBUFFERSPROC              pglGenBuffers = nullptr;
static PFNGLBINDBUFFERPROC              pglBindBuffer = nullptr;
static PFNGLBUFFERDATAPROC              pglBufferData = nullptr;
static PFNGLGETATTRIBLOCATIONPROC       pglGetAttribLocation = nullptr;
static PFNGLENABLEVERTEXATTRIBARRAYPROC pglEnableVertexAttribArray = nullptr;
static PFNGLVERTEXATTRIBPOINTERPROC     pglVertexAttribPointer = nullptr;

static void* GetGLProc(const char* name)
{
    void* p = (void*)wglGetProcAddress(name);
    if (p == 0 || p == (void*)0x1 || p == (void*)0x2 || p == (void*)0x3 || p == (void*)-1)
    {
        HMODULE ogl = GetModuleHandleW(L"opengl32.dll");
        p = (void*)GetProcAddress(ogl, name);
    }
    return p;
}

static bool LoadGLFunctions()
{
    pglCreateShader            = (PFNGLCREATESHADERPROC)           GetGLProc("glCreateShader");
    pglShaderSource            = (PFNGLSHADERSOURCEPROC)           GetGLProc("glShaderSource");
    pglCompileShader           = (PFNGLCOMPILESHADERPROC)          GetGLProc("glCompileShader");
    pglGetShaderiv             = (PFNGLGETSHADERIVPROC)            GetGLProc("glGetShaderiv");
    pglGetShaderInfoLog        = (PFNGLGETSHADERINFOLOGPROC)       GetGLProc("glGetShaderInfoLog");
    pglCreateProgram           = (PFNGLCREATEPROGRAMPROC)          GetGLProc("glCreateProgram");
    pglAttachShader            = (PFNGATTACHSHADERPROC)            GetGLProc("glAttachShader");
    pglLinkProgram             = (PFNGLLINKPROGRAMPROC)            GetGLProc("glLinkProgram");
    pglGetProgramiv            = (PFNGLGETPROGRAMIVPROC)           GetGLProc("glGetProgramiv");
    pglGetProgramInfoLog       = (PFNGLGETPROGRAMINFOLOGPROC)      GetGLProc("glGetProgramInfoLog");
    pglUseProgram              = (PFNGLUSEPROGRAMPROC)             GetGLProc("glUseProgram");
    pglDeleteShader            = (PFNGLDELETESHADERPROC)           GetGLProc("glDeleteShader");
    pglDeleteProgram           = (PFNGLDELETEPROGRAMPROC)          GetGLProc("glDeleteProgram");
    pglGetUniformLocation      = (PFNGLGETUNIFORMLOCATIONPROC)     GetGLProc("glGetUniformLocation");
    pglUniform1f               = (PFNGLUNIFORM1FPROC)              GetGLProc("glUniform1f");
    pglUniform2f               = (PFNGLUNIFORM2FPROC)              GetGLProc("glUniform2f");
    pglGenBuffers              = (PFNGLGENBUFFERSPROC)             GetGLProc("glGenBuffers");
    pglBindBuffer              = (PFNGLBINDBUFFERPROC)             GetGLProc("glBindBuffer");
    pglBufferData              = (PFNGLBUFFERDATAPROC)             GetGLProc("glBufferData");
    pglGetAttribLocation       = (PFNGLGETATTRIBLOCATIONPROC)      GetGLProc("glGetAttribLocation");
    pglEnableVertexAttribArray = (PFNGLENABLEVERTEXATTRIBARRAYPROC)GetGLProc("glEnableVertexAttribArray");
    pglVertexAttribPointer     = (PFNGLVERTEXATTRIBPOINTERPROC)    GetGLProc("glVertexAttribPointer");

    return pglCreateShader && pglShaderSource && pglCompileShader &&
        pglGetShaderiv && pglGetShaderInfoLog && pglCreateProgram &&
        pglAttachShader && pglLinkProgram && pglGetProgramiv &&
        pglGetProgramInfoLog && pglUseProgram && pglDeleteShader &&
        pglDeleteProgram && pglGetUniformLocation && pglUniform1f &&
        pglUniform2f && pglGenBuffers && pglBindBuffer &&
        pglBufferData && pglGetAttribLocation &&
        pglEnableVertexAttribArray && pglVertexAttribPointer;
}

struct App
{
    HWND   hwnd = nullptr;
    HDC    hdc = nullptr;
    HGLRC  hglrc = nullptr;

    int width = 1280;
    int height = 720;

    GLuint program = 0;
    GLuint vbo = 0;

    GLint uTime = -1;
    GLint uRes = -1;
    GLint aPos = -1;

    std::chrono::steady_clock::time_point start;
} g_app;


static const char* kVertexShader = R"GLSL(
#version 120
attribute vec2 aPos;
varying vec2 vUV;
void main()
{
    vUV = aPos * 0.5 + 0.5;
    gl_Position = vec4(aPos, 0.0, 1.0);
}
)GLSL";

// FC = gl_FragCoord.xy
// r  = resolution
// t  = time
// o  = gl_FragColor
static const char* kFragmentShader = R"GLSL(
#version 120

uniform vec2 r;
uniform float t;

mat2 rotate2D(float a)
{
    float c = cos(a), s = sin(a);
    return mat2(c,-s,s,c);
}

vec3 hsv(float h, float s, float v)
{
    vec3 k = vec3(1.0, 2.0/3.0, 1.0/3.0);
    vec3 p = abs(fract(vec3(h) + k) * 6.0 - 3.0);
    return v * mix(vec3(1.0), clamp(p - 1.0, 0.0, 1.0), clamp(s, 0.0, 1.0));
}

void main()
{
    vec2 FC = gl_FragCoord.xy;
    vec4 o = vec4(0.0);

    for(float i=0.0, g=0.0, e=0.0, s=0.0; ++i < 65.0;)
    {
        vec3 p = vec3((FC - 0.5 * r) / r.x * 0.5 + vec2(0.0, 1.3), g - 1.0);
        p.zx *= rotate2D(t * 0.5 + 1.0);
        s = 1.8;

        for(int j=0; j++ < 18;)
        {
            e = 5.4 / max(dot(p, p * 0.5), 1e-4);
            s *= e;
            p = vec3(0.0, 4.0, 0.7) - abs(abs(p) * e - vec3(2.3, 3.98 + e * 0.12, 4.0));
        }

        g += p.y / max(s, 1e-4);
        s = log2(max(s, 1e-4)) + g * g;

        o.rgb += 0.016 - hsv(0.25 / max(abs(p.y), 1e-3) * sign(p.y == 0.0 ? 1.0 : p.y),
                             p.z * 0.1,
                             s / 1e3);
    }

    gl_FragColor = vec4(clamp(o.rgb, 0.0, 1.0), 1.0);
}
)GLSL";

// ------------------------------------------------------------
// Shader helpers
// ------------------------------------------------------------

static void ShowText(const char* title, const char* text)
{
    MessageBoxA(nullptr, text, title, MB_ICONERROR | MB_OK);
}

static GLuint CompileShader(GLenum type, const char* src)
{
    GLuint sh = pglCreateShader(type);
    pglShaderSource(sh, 1, &src, nullptr);
    pglCompileShader(sh);

    GLint ok = 0;
    pglGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        GLint logLen = 0;
        pglGetShaderiv(sh, GL_INFO_LOG_LENGTH, &logLen);
        if (logLen < 1) logLen = 4096;

        char* log = (char*)malloc((size_t)logLen + 1);
        if (log)
        {
            GLsizei outLen = 0;
            pglGetShaderInfoLog(sh, logLen, &outLen, log);
            log[outLen] = 0;
            ShowText(type == GL_VERTEX_SHADER ? "Vertex shader compile error" : "Fragment shader compile error", log);
            free(log);
        }
        pglDeleteShader(sh);
        return 0;
    }

    return sh;
}

static GLuint LinkProgram(GLuint vs, GLuint fs)
{
    GLuint prog = pglCreateProgram();
    pglAttachShader(prog, vs);
    pglAttachShader(prog, fs);
    pglLinkProgram(prog);

    GLint ok = 0;
    pglGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        GLint logLen = 0;
        pglGetProgramiv(prog, GL_INFO_LOG_LENGTH, &logLen);
        if (logLen < 1) logLen = 4096;

        char* log = (char*)malloc((size_t)logLen + 1);
        if (log)
        {
            GLsizei outLen = 0;
            pglGetProgramInfoLog(prog, logLen, &outLen, log);
            log[outLen] = 0;
            ShowText("Program link error", log);
            free(log);
        }
        pglDeleteProgram(prog);
        return 0;
    }

    return prog;
}


static bool SetupPixelFormat(HDC hdc)
{
    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.cStencilBits = 8;
    pfd.iLayerType = PFD_MAIN_PLANE;

    int pf = ChoosePixelFormat(hdc, &pfd);
    if (!pf) return false;
    if (!SetPixelFormat(hdc, pf, &pfd)) return false;
    return true;
}

static bool InitOpenGL(HWND hwnd)
{
    g_app.hdc = GetDC(hwnd);
    if (!g_app.hdc) return false;

    if (!SetupPixelFormat(g_app.hdc)) return false;

    g_app.hglrc = wglCreateContext(g_app.hdc);
    if (!g_app.hglrc) return false;

    if (!wglMakeCurrent(g_app.hdc, g_app.hglrc)) return false;

    if (!LoadGLFunctions())
    {
        ShowText("OpenGL", "Failed to load required OpenGL functions.");
        return false;
    }

    GLuint vs = CompileShader(GL_VERTEX_SHADER, kVertexShader);
    if (!vs) return false;

    GLuint fs = CompileShader(GL_FRAGMENT_SHADER, kFragmentShader);
    if (!fs)
    {
        pglDeleteShader(vs);
        return false;
    }

    g_app.program = LinkProgram(vs, fs);
    pglDeleteShader(vs);
    pglDeleteShader(fs);

    if (!g_app.program) return false;

    pglUseProgram(g_app.program);

    g_app.uTime = pglGetUniformLocation(g_app.program, "t");
    g_app.uRes  = pglGetUniformLocation(g_app.program, "r");
    g_app.aPos  = pglGetAttribLocation(g_app.program, "aPos");

    const float quad[] =
    {
        -1.f, -1.f,
         1.f, -1.f,
         1.f,  1.f,

        -1.f, -1.f,
         1.f,  1.f,
        -1.f,  1.f
    };

    pglGenBuffers(1, &g_app.vbo);
    pglBindBuffer(GL_ARRAY_BUFFER, g_app.vbo);
    pglBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

    pglEnableVertexAttribArray((GLuint)g_app.aPos);
    pglVertexAttribPointer((GLuint)g_app.aPos, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, (void*)0);

    glDisable(GL_DEPTH_TEST);
    glClearColor(0.f, 0.f, 0.f, 1.f);

    g_app.start = std::chrono::steady_clock::now();
    return true;
}

static void CleanupOpenGL()
{
    if (g_app.program)
    {
        pglDeleteProgram(g_app.program);
        g_app.program = 0;
    }

    if (g_app.hglrc)
    {
        wglMakeCurrent(nullptr, nullptr);
        wglDeleteContext(g_app.hglrc);
        g_app.hglrc = nullptr;
    }

    if (g_app.hdc && g_app.hwnd)
    {
        ReleaseDC(g_app.hwnd, g_app.hdc);
        g_app.hdc = nullptr;
    }
}

static void Render()
{
    auto now = std::chrono::steady_clock::now();
    float timeSec = std::chrono::duration<float>(now - g_app.start).count();

    glViewport(0, 0, g_app.width, g_app.height);
    glClear(GL_COLOR_BUFFER_BIT);

    pglUseProgram(g_app.program);
    pglUniform1f(g_app.uTime, timeSec);
    pglUniform2f(g_app.uRes, (float)g_app.width, (float)g_app.height);

    pglBindBuffer(GL_ARRAY_BUFFER, g_app.vbo);
    pglEnableVertexAttribArray((GLuint)g_app.aPos);
    pglVertexAttribPointer((GLuint)g_app.aPos, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, (void*)0);

    glDrawArrays(GL_TRIANGLES, 0, 6);
    SwapBuffers(g_app.hdc);
}


static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_SIZE:
        g_app.width  = LOWORD(lParam);
        g_app.height = HIWORD(lParam);
        return 0;

    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE)
        {
            DestroyWindow(hwnd);
            return 0;
        }
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}


int wmain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
    WNDCLASSW wc = {};
    wc.style         = CS_OWNDC;
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = L"TweetGLSLGLWindow";
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);

    if (!RegisterClassW(&wc))
        return 0;

    RECT rc = { 0, 0, 1280, 720 };
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);

    HWND hwnd = CreateWindowW(
        wc.lpszClassName,
        L"Tweet GLSL - OpenGL Fragment Shader",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rc.right - rc.left,
        rc.bottom - rc.top,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!hwnd)
        return 0;

    g_app.hwnd = hwnd;

    if (!InitOpenGL(hwnd))
    {
        CleanupOpenGL();
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    bool running = true;

    while (running)
    {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (!running)
            break;

        Render();
    }

    CleanupOpenGL();
    return 0;
}