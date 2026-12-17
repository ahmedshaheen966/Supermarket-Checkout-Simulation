// GuiCanvas.h  --  Esmail B1
// The ONLY place that talks to the CMU graphics library (see GuiCanvas.cpp). Everything else in the GUI
// draws through these few methods, so the library is used "for rendering only" (PDF rule) and, if a
// CMU call has a different spelling in your copy of the library, ONLY GuiCanvas.cpp needs fixing.
#ifndef GUI_CANVAS_H
#define GUI_CANVAS_H

struct GuiColor {
    int r, g, b;
    GuiColor(int r = 0, int g = 0, int b = 0) : r(r), g(g), b(b) {}
};

class GuiCanvas {
private:
    struct Impl;                 // holds the CMU window; hidden so no other file includes the library
    Impl* impl;
    int   width, height;

    GuiCanvas(const GuiCanvas&);
    GuiCanvas& operator=(const GuiCanvas&);

public:
    GuiCanvas(int width, int height, const char* title);
    ~GuiCanvas();

    int getWidth() const  { return width; }
    int getHeight() const { return height; }

    void fillRect(int x1, int y1, int x2, int y2, GuiColor fill, GuiColor border);
    void frameRect(int x1, int y1, int x2, int y2, GuiColor border);   // outline only
    void text(int x, int y, const char* s, GuiColor color);            // (x, y) = top-left of the text
    void present();                                                     // show everything drawn so far
    bool pollClick(int& x, int& y);                                     // non-blocking; true if a click happened
    void sleepMs(int ms);
};

#endif
