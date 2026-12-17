// GuiUI.h  --  Esmail B1 (bonus): graphical view of the running simulation
//
// Rules from the PDF that this design follows:
//  * driven by the SAME Simulator and the SAME data structures: it only READS them (no second
//    simulation); drawing code lives in this module, never in the engine;
//  * the library is used for drawing only (GuiCanvas); no simulation data is kept in a library container;
//  * shows: timestep + stats strip, every counter coloured by state (with customer id and time),
//    every counter queue and the Express queue (Express / Regular in different colours), the
//    inventory with TN_LOW / TN_OUT highlighting, the transaction history (latest first), a legend,
//    and Play / Pause / Step / speed controls.
//
// CONTRACT (read-only methods used besides those listed in ConsoleUI.h):
//   Customer getNumItems()                         Transaction getNumber() getCustomerId() getCounterNumber() getBillTotal()
//   TransactionManager getRevenue() getRecent(Transaction**, int)   (newest first)
#ifndef GUI_UI_H
#define GUI_UI_H

#include "SimulationView.h"
#include "GuiCanvas.h"
#include "Simulator.h"
#include "Array.h"
#include "Counter.h"

class CheckoutQueues;
class Inventory;
class TransactionManager;

class GuiUI : public SimulationView {
private:
    struct Rect { int x1, y1, x2, y2; };
    enum Tone { TN_BG, TN_PANEL, TN_BORDER, TN_TEXT, TN_MUTED, TN_HEADER, TN_WHITE, TN_FREE, TN_BUSY, TN_BREAK, TN_NOT_OPEN,
                TN_EXPRESS_CUST, TN_REGULAR_CUST, TN_LOW, TN_OUT, TN_BAR, TN_BAR_BACK, TN_BUTTON, TN_BUTTON_ON };
    enum Layout { WIN_W = 1280, WIN_H = 840, MARGIN = 16, GAP = 10, BOX_H = 64, ITEM_H = 22,
                  LEGEND_Y = 758, CONTROL_Y = 790, SPEED_LEVELS = 5 };

    const Simulator&    sim;
    Array<Counter*>&    counters;
    CheckoutQueues&     queues;
    Inventory&          inventory;
    TransactionManager& transactions;
    GuiCanvas           canvas;

    int  lowStockLimit;
    int  maxStockSeen;           // scale of the inventory bars
    bool playing;
    bool finished;
    int  speed;                  // 0 (slowest) .. SPEED_LEVELS-1
    Rect btnPlay, btnPause, btnStep, btnSlower, btnFaster;

    static GuiColor tone(Tone t);
    static int  delayMs(int speedLevel);
    static bool inside(const Rect& r, int x, int y);

    void draw();
    void drawHeader();
    int  drawCounters(int y);                 // returns the y below the counters + their queues
    int  drawExpress(int y);
    void drawInventory(int x1, int x2, int y, int rows);
    void drawHistory(int x1, int x2, int y, int rows);
    void drawLegend();
    void drawControls();
    void box(int x1, int y1, int x2, int y2, Tone fill);
    void label(int x, int y, Tone color, const char* format, ...);
    void button(const Rect& r, const char* caption, bool highlighted);
    void handleClick(int x, int y, bool& stepRequested);

    GuiUI(const GuiUI&);
    GuiUI& operator=(const GuiUI&);

public:
    GuiUI(const Simulator& sim, Array<Counter*>& counters, CheckoutQueues& queues,
          Inventory& inventory, TransactionManager& transactions, int lowStockLimit = 12);

    // SimulationView
    void afterStep();    // draws, then waits for Step, or (when playing) for the speed delay
    void onFinish();     // draws the final state and waits for a click. Call it AFTER the output file is written.
};

#endif
