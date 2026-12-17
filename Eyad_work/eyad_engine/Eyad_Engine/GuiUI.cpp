// GuiUI.cpp  --  Esmail B1
#ifdef USE_GUI

#include "GuiUI.h"
#include "Customer.h"
#include "CheckoutQueues.h"
#include "Inventory.h"
#include "TransactionManager.h"
#include <cstdio>
#include <cstdarg>

// ------------------------------------------------------------------ small helpers

GuiColor GuiUI::tone(Tone t)
{
    switch (t) {
        case TN_BG:           return GuiColor(236, 240, 243);
        case TN_PANEL:        return GuiColor(255, 255, 255);
        case TN_BORDER:       return GuiColor(160, 172, 184);
        case TN_TEXT:         return GuiColor(30, 40, 50);
        case TN_MUTED:        return GuiColor(120, 130, 140);
        case TN_HEADER:       return GuiColor(70, 150, 178);
        case TN_WHITE:        return GuiColor(255, 255, 255);
        case TN_FREE:      return GuiColor(200, 232, 200);
        case TN_BUSY:      return GuiColor(250, 220, 175);
        case TN_BREAK:        return GuiColor(208, 208, 208);
        case TN_NOT_OPEN:  return GuiColor(255, 255, 255);
        case TN_EXPRESS_CUST: return GuiColor(248, 200, 200);
        case TN_REGULAR_CUST: return GuiColor(200, 216, 250);
        case TN_LOW:          return GuiColor(235, 150, 40);
        case TN_OUT:          return GuiColor(200, 60, 60);
        case TN_BAR:          return GuiColor(130, 196, 145);
        case TN_BAR_BACK:     return GuiColor(228, 232, 236);
        case TN_BUTTON:       return GuiColor(222, 230, 237);
        case TN_BUTTON_ON:    return GuiColor(120, 190, 212);
    }
    return GuiColor(0, 0, 0);
}

int GuiUI::delayMs(int level)
{
    static const int table[SPEED_LEVELS] = { 800, 400, 200, 100, 40 };    // constants, not state
    return table[level];
}

bool GuiUI::inside(const Rect& r, int x, int y)
{
    return x >= r.x1 && x <= r.x2 && y >= r.y1 && y <= r.y2;
}

void GuiUI::box(int x1, int y1, int x2, int y2, Tone fill)
{
    canvas.fillRect(x1, y1, x2, y2, tone(fill), tone(TN_BORDER));
}

void GuiUI::label(int x, int y, Tone color, const char* format, ...)
{
    char buffer[200];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    canvas.text(x, y, buffer, tone(color));
}

void GuiUI::button(const Rect& r, const char* caption, bool highlighted)
{
    box(r.x1, r.y1, r.x2, r.y2, highlighted ? TN_BUTTON_ON : TN_BUTTON);
    label(r.x1 + 10, r.y1 + 8, TN_TEXT, "%s", caption);
}

// ------------------------------------------------------------------ construction

GuiUI::GuiUI(const Simulator& sim, Array<Counter*>& counters, CheckoutQueues& queues,
             Inventory& inventory, TransactionManager& transactions, int lowStockLimit)
    : sim(sim), counters(counters), queues(queues), inventory(inventory),
      transactions(transactions), canvas(WIN_W, WIN_H, "Supermarket Rush"),
      lowStockLimit(lowStockLimit), maxStockSeen(1), playing(false), finished(false), speed(1)
{
    const int y1 = CONTROL_Y, y2 = CONTROL_Y + 30;
    Rect play   = { MARGIN,        y1, MARGIN + 90,  y2 };
    Rect pause  = { MARGIN + 100,  y1, MARGIN + 190, y2 };
    Rect step   = { MARGIN + 200,  y1, MARGIN + 290, y2 };
    Rect slower = { 400,           y1, 430,          y2 };
    Rect faster = { 430 + 5 * 18 + 6, y1, 430 + 5 * 18 + 36, y2 };
    btnPlay = play; btnPause = pause; btnStep = step; btnSlower = slower; btnFaster = faster;
}

// ------------------------------------------------------------------ drawing

void GuiUI::draw()
{
    canvas.fillRect(0, 0, WIN_W, WIN_H, tone(TN_BG), tone(TN_BG));
    drawHeader();
    int y = drawCounters(80);
    y = drawExpress(y);

    const int panelBottom = LEGEND_Y - 8;
    int rows = (panelBottom - (y + 34)) / 24;
    if (rows < 1) rows = 1;
    const int mid = WIN_W / 2;
    drawInventory(MARGIN, mid - 6, y, rows);
    drawHistory(mid + 6, WIN_W - MARGIN, y, rows);

    drawLegend();
    drawControls();
    canvas.present();
}

void GuiUI::drawHeader()
{
    box(0, 0, WIN_W, 40, TN_HEADER);
    label(MARGIN, 12, TN_WHITE, "Supermarket Rush - Timestep %d", sim.getCurrentTime());
    if (finished)
        label(WIN_W - 430, 12, TN_WHITE, "SIMULATION FINISHED - click anywhere to close");

    int regularWaiting = queues.holdingCount();
    for (int i = 0; i < counters.size(); ++i)
        regularWaiting += counters[i]->getLine().getCount();

    box(0, 40, WIN_W, 70, TN_PANEL);
    // each figure at its own fixed x, so the strip never depends on runs of spaces
    label(MARGIN,       48, TN_TEXT, "Express waiting: %d", queues.expressCount());
    label(MARGIN + 200, 48, TN_TEXT, "Regular waiting: %d", regularWaiting);
    label(MARGIN + 400, 48, TN_TEXT, "In-Service: %d", sim.getInServiceCount());
    label(MARGIN + 560, 48, TN_TEXT, "Done: %d", sim.getDoneCount());
    label(MARGIN + 690, 48, TN_TEXT, "Unserved: %d", sim.getUnservedCount());
    label(MARGIN + 840, 48, TN_TEXT, "Revenue: %d", transactions.getRevenue());
}

// Every counter as a coloured box + its own queue underneath. Returns the y below them.
int GuiUI::drawCounters(int y)
{
    const int n = counters.size();
    const int perRow = (n < 8) ? (n > 0 ? n : 1) : 8;
    const int rows = (n + perRow - 1) / perRow;
    const int bw = (WIN_W - 2 * MARGIN - (perRow - 1) * GAP) / perRow;
    const int maxQ = (rows == 1) ? 6 : 3;                       // queue entries shown under a counter
    const int rowH = BOX_H + 8 + maxQ * (ITEM_H + 4) + 10;

    label(MARGIN, y, TN_TEXT, "Checkout Counters");
    const int top = y + 22;

    for (int i = 0; i < n; ++i) {
        const Counter* c = counters[i];
        const int bx = MARGIN + (i % perRow) * (bw + GAP);
        const int by = top + (i / perRow) * rowH;

        Tone fill = TN_FREE;
        switch (c->getState()) {
            case NOT_OPEN: fill = TN_NOT_OPEN; break;
            case FREE:     fill = TN_FREE;     break;
            case BUSY:     fill = TN_BUSY;     break;
            case ON_BREAK: fill = TN_BREAK;    break;
        }
        box(bx, by, bx + bw, by + BOX_H, fill);
        label(bx + 8, by + 6, TN_TEXT, "Counter %d (%s)", c->getNumber(),
              c->getType() == EXPRESS_COUNTER ? "Express" : "Standard");
        switch (c->getState()) {
            case NOT_OPEN:
                label(bx + 8, by + 26, TN_MUTED, "NOT OPEN");
                label(bx + 8, by + 44, TN_MUTED, "opens at t=%d", c->getOpenTime());
                break;
            case FREE:
                label(bx + 8, by + 26, TN_TEXT, "FREE");
                break;
            case BUSY:
                label(bx + 8, by + 26, TN_TEXT, "BUSY - customer %d", c->getCurrentCustomer()->getId());
                label(bx + 8, by + 44, TN_TEXT, "until t=%d", c->getServiceEnd());
                break;
            case ON_BREAK:
                label(bx + 8, by + 26, TN_TEXT, "ON BREAK");
                label(bx + 8, by + 44, TN_TEXT, "until t=%d", c->getBreakEnd());
                break;
        }

        // the counter's queue (Regular customers, front first)
        const int qn = c->getLine().getCount();
        int qy = by + BOX_H + 8;
        if (qn == 0) {
            label(bx + 4, qy + 4, TN_MUTED, "Queue: (empty)");
        } else {
            const int shown = (qn <= maxQ) ? qn : maxQ - 1;
            for (int k = 0; k < shown; ++k) {
                const Customer* cust = c->getLine().itemAt(k);
                box(bx, qy, bx + bw, qy + ITEM_H, TN_REGULAR_CUST);
                label(bx + 8, qy + 4, TN_TEXT, "#%d - %d item%s", cust->getId(), cust->getNumItems(),
                      cust->getNumItems() == 1 ? "" : "s");
                qy += ITEM_H + 4;
            }
            if (qn > shown)
                label(bx + 8, qy + 4, TN_MUTED, "+%d more", qn - shown);
        }
    }
    return top + rows * rowH;
}

// The store-wide Express priority queue, best customer on the left.
int GuiUI::drawExpress(int y)
{
    label(MARGIN, y, TN_TEXT, "Express Priority Queue (next customer to serve is on the left)");
    const int holding = queues.holdingCount();
    if (holding > 0)
        label(WIN_W - 330, y, TN_MUTED, "Holding (no counter open): %d", holding);

    const int by = y + 22;
    const int n = queues.expressCount();
    if (n == 0) {
        label(MARGIN + 4, by + 4, TN_MUTED, "(empty)");
        return by + ITEM_H + 16;
    }

    const int itemW = 104, step = itemW + 6;
    const int capacity = (WIN_W - 2 * MARGIN + 6) / step;
    const int shown = (n <= capacity) ? n : capacity - 1;
    Customer** list = new Customer*[n];
    queues.getExpressInOrder(list, n);
    for (int i = 0; i < shown; ++i) {
        const int x = MARGIN + i * step;
        box(x, by, x + itemW, by + ITEM_H, TN_EXPRESS_CUST);
        label(x + 6, by + 4, TN_TEXT, "#%d - %d item%s", list[i]->getId(), list[i]->getNumItems(),
              list[i]->getNumItems() == 1 ? "" : "s");
    }
    if (n > shown)
        label(MARGIN + shown * step + 4, by + 4, TN_MUTED, "+%d more", n - shown);
    delete[] list;                                   // the array only, never the customers
    return by + ITEM_H + 16;
}

void GuiUI::drawInventory(int x1, int x2, int y, int rows)
{
    box(x1, y, x2, LEGEND_Y - 8, TN_PANEL);
    label(x1 + 8, y + 8, TN_TEXT, "Inventory");

    const int count = inventory.productCount();
    Product** list = new Product*[count > 0 ? count : 1];
    const int got = inventory.getAllProducts(list, count);
    for (int i = 0; i < got; ++i)
        if (list[i]->getStock() > maxStockSeen) maxStockSeen = list[i]->getStock();

    const int barX = x1 + 150, barW = (x2 - x1) - 150 - 120;
    const int shown = (got <= rows) ? got : rows - 1;
    for (int i = 0; i < shown; ++i) {
        const int ry = y + 34 + i * 24;
        const int stock = list[i]->getStock();
        label(x1 + 10, ry + 3, TN_TEXT, "%s", list[i]->getName());
        box(barX, ry, barX + barW, ry + 16, TN_BAR_BACK);
        const int fillW = (int)((long long)stock * barW / maxStockSeen);
        if (fillW > 0)
            canvas.fillRect(barX, ry, barX + fillW, ry + 16,
                            tone(stock <= lowStockLimit ? TN_LOW : TN_BAR), tone(TN_BORDER));
        label(barX + barW + 10, ry + 2, TN_TEXT, "%d", stock);
        if (stock == 0)
            label(barX + barW + 52, ry + 2, TN_OUT, "OUT");
        else if (stock <= lowStockLimit)
            label(barX + barW + 52, ry + 2, TN_LOW, "LOW");
    }
    if (got > shown)
        label(x1 + 10, y + 34 + shown * 24 + 3, TN_MUTED, "+%d more products", got - shown);
    delete[] list;
}

void GuiUI::drawHistory(int x1, int x2, int y, int rows)
{
    box(x1, y, x2, LEGEND_Y - 8, TN_PANEL);
    label(x1 + 8, y + 8, TN_TEXT, "Transaction History (latest first)");

    Transaction** list = new Transaction*[rows];
    const int got = transactions.getRecent(list, rows);
    if (got == 0)
        label(x1 + 10, y + 37, TN_MUTED, "(no transactions yet)");
    for (int i = 0; i < got; ++i) {
        const int ry = y + 34 + i * 24;
        box(x1 + 8, ry, x2 - 8, ry + 20, TN_BG);
        label(x1 + 16, ry + 3, TN_TEXT, "T%d   customer %d - C%d", list[i]->getNumber(),
              list[i]->getCustomerId(), list[i]->getCounterNumber());
        label(x2 - 130, ry + 3, TN_TEXT, "total %d", list[i]->getBillTotal());
    }
    delete[] list;
}

void GuiUI::drawLegend()
{
    box(MARGIN, LEGEND_Y, WIN_W - MARGIN, LEGEND_Y + 26, TN_BG);
    struct Entry { Tone color; const char* name; };
    const Entry entries[8] = {
        { TN_FREE, "Free" }, { TN_BUSY, "Busy" }, { TN_BREAK, "On break" }, { TN_NOT_OPEN, "Not open" },
        { TN_EXPRESS_CUST, "Express customer" }, { TN_REGULAR_CUST, "Regular customer" },
        { TN_LOW, "Low stock" }, { TN_OUT, "Out of stock" }
    };
    const int xs[8] = { 26, 120, 214, 330, 440, 600, 760, 880 };
    for (int i = 0; i < 8; ++i) {
        box(xs[i], LEGEND_Y + 6, xs[i] + 14, LEGEND_Y + 20, entries[i].color);
        label(xs[i] + 20, LEGEND_Y + 6, TN_TEXT, "%s", entries[i].name);
    }
}

void GuiUI::drawControls()
{
    button(btnPlay,  "Play",  playing && !finished);
    button(btnPause, "Pause", !playing && !finished);
    button(btnStep,  "Step",  false);

    label(330, CONTROL_Y + 8, TN_TEXT, "Speed:");
    button(btnSlower, "-", false);
    for (int i = 0; i < SPEED_LEVELS; ++i)
        box(430 + i * 18, CONTROL_Y + 6, 430 + i * 18 + 14, CONTROL_Y + 24, i <= speed ? TN_BUTTON_ON : TN_BUTTON);
    button(btnFaster, "+", false);

    label(WIN_W - 150, CONTROL_Y + 8, TN_MUTED, finished ? "finished" : (playing ? "PLAYING" : "PAUSED"));
}

// ------------------------------------------------------------------ interaction

void GuiUI::handleClick(int x, int y, bool& stepRequested)
{
    if (inside(btnPlay, x, y))        playing = true;
    else if (inside(btnPause, x, y))  playing = false;
    else if (inside(btnStep, x, y))   { playing = false; stepRequested = true; }
    else if (inside(btnSlower, x, y)) { if (speed > 0) --speed; }
    else if (inside(btnFaster, x, y)) { if (speed < SPEED_LEVELS - 1) ++speed; }
    else return;
    draw();                                   // refresh the highlighted buttons
}

// Called after every simulation step. Paused: wait until Step (or Play) is clicked.
// Playing: wait the speed delay (still listening to the buttons), then continue.
void GuiUI::afterStep()
{
    draw();
    bool stepRequested = false;
    int waited = 0;
    for (;;) {
        int x = 0, y = 0;
        if (canvas.pollClick(x, y))
            handleClick(x, y, stepRequested);
        if (stepRequested)
            return;
        if (playing && waited >= delayMs(speed))
            return;
        canvas.sleepMs(10);
        waited = playing ? waited + 10 : 0;
    }
}

void GuiUI::onFinish()
{
    finished = true;
    playing = false;
    draw();
    int x = 0, y = 0;
    while (!canvas.pollClick(x, y))
        canvas.sleepMs(20);
}

#endif // USE_GUI
