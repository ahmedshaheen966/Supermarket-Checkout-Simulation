// GuiCanvas.cpp  --  Esmail B1   (the only file that includes the CMU graphics library)
//
// Setup in Visual Studio: copy the "CMUgraphicsLib" folder of the course template next to the
// project, add it to the include path and link its .lib exactly as the template does, then
// define USE_GUI (see GuiConfig.h).
#ifdef USE_GUI

#include "GuiCanvas.h"
#include "CMUgraphicsLib/CMUgraphics.h"
#include <string>                // ONLY to hand text to the library (DrawString takes a string)
#include <cstdlib>
#ifdef _WIN32
  #ifndef NOMINMAX
  #define NOMINMAX
  #endif
  #include <windows.h>
#else
  #include <unistd.h>
#endif

struct GuiCanvas::Impl {
    window* w;
};

GuiCanvas::GuiCanvas(int width, int height, const char* title)
    : impl(new Impl), width(width), height(height)
{
    impl->w = new window(width, height, 20, 20);
    impl->w->ChangeTitle(title);
    impl->w->SetBuffering(true);          // draw off-screen, show on present(): no flicker
}

GuiCanvas::~GuiCanvas()
{
    delete impl->w;
    delete impl;
}

void GuiCanvas::fillRect(int x1, int y1, int x2, int y2, GuiColor fill, GuiColor border)
{
    impl->w->SetBrush(color(fill.r, fill.g, fill.b));
    impl->w->SetPen(color(border.r, border.g, border.b), 1);
    impl->w->DrawRectangle(x1, y1, x2, y2, FILLED);
}

void GuiCanvas::frameRect(int x1, int y1, int x2, int y2, GuiColor border)
{
    impl->w->SetPen(color(border.r, border.g, border.b), 1);
    impl->w->DrawRectangle(x1, y1, x2, y2, FRAME);
}

void GuiCanvas::text(int x, int y, const char* s, GuiColor c)
{
    impl->w->SetPen(color(c.r, c.g, c.b), 1);
    impl->w->DrawString(x, y, std::string(s));
}

void GuiCanvas::present()
{
    impl->w->UpdateBuffer();
}

bool GuiCanvas::pollClick(int& x, int& y)
{
    int cx = 0, cy = 0;
    clicktype t = impl->w->GetMouseClick(cx, cy);   // does not wait
    if (t == NO_CLICK)
        return false;
    x = cx;
    y = cy;
    return true;
}

void GuiCanvas::sleepMs(int ms)
{
#ifdef _WIN32
    Sleep(ms);
#else
    if (std::getenv("MOCK_NO_SLEEP") == NULL)       // lets the automatic test run fast
        usleep(ms * 1000);
#endif
}

#endif // USE_GUI
