// LeakCheck.h  --  Esmail T24 (leak check, no global variables needed)
//
// Visual Studio (Debug build): enableLeakCheck() makes the C runtime print
// "Detected memory leaks!" in the Output window when the program ends, if anything
// that was allocated with new / malloc was never freed.
// Other compilers: it does nothing -- use  valgrind --leak-check=full ./program
// or  g++ -fsanitize=address  instead.
//
// Usage: first line of main():   enableLeakCheck();
#ifndef LEAK_CHECK_H
#define LEAK_CHECK_H

#if defined(_MSC_VER) && defined(_DEBUG)
    #define _CRTDBG_MAP_ALLOC
    #include <stdlib.h>
    #include <crtdbg.h>
#endif

inline void enableLeakCheck()
{
#if defined(_MSC_VER) && defined(_DEBUG)
    _CrtSetDbgFlag(_CrtSetDbgFlag(_CRTDBG_REPORT_FLAG) | _CRTDBG_LEAK_CHECK_DF);
#endif
}

#endif
