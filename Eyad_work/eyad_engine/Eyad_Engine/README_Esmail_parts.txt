ESMAIL'S PARTS  (T21 ConsoleUI, T24 Cleanup + leak check, B1 GUI)  -- written by Eyad
=====================================================================================

FILES
  SimulationView.h            what main needs from any UI: afterStep(), onFinish()
  ConsoleUI.h / .cpp          T21  Silent / Interactive mode, snapshot after every time step
  Cleanup.h / .cpp            T24  deletes every object exactly once (ownership table inside Cleanup.h)
  LeakCheck.h                 T24  enableLeakCheck()  -> Visual Studio prints leaks at exit (Debug build)
  GuiUI.h / .cpp              B1   graphical view (Step / Play / Pause / speed, legend, inventory, history)
  GuiCanvas.h / .cpp          B1   the ONLY file that calls the CMU graphics library
  GuiConfig.h                 B1   one line to switch the GUI on (#define USE_GUI)
  gui_demo1.txt, gui_demo2.txt   two inputs that look good in the GUI (queues, breaks, low stock, undo)
  make_cp2_package.py         T23  checks and zips the Checkpoint 2 package
  ID.txt                      T23  fill in the missing e-mails
  testing_only/               NOT for Visual Studio: an imitation of the CMU library used to test the GUI layout

HOW MAIN (Shahin, T25) USES THEM
    #include "LeakCheck.h"          // first include
    int main() {
        enableLeakCheck();
        ... Loader builds counters, products, events, registry ...
        Simulator sim(config, counters, events, queues, inventory, transactions);

        ConsoleUI console(sim, counters, queues, inventory, transactions);
        console.askMode();                                   // 1 = Silent, 2 = Interactive
        SimulationView* view = &console;
        // GUI instead (needs USE_GUI):   GuiUI gui(sim, counters, queues, inventory, transactions);  view = &gui;

        while (!sim.isFinished()) { sim.step(); view->afterStep(); }
        ... write the output file ...
        view->onFinish();                                    // after the file is written (GUI waits for a click)
        Cleanup::Report r = Cleanup::releaseAll(counters, events, transactions, registry, inventory);
        Cleanup::print(r);
    }

WHAT THE UIs AND CLEANUP NEED FROM THE OTHER MODULES  (read-only unless it says destroyAll)
    Counter             getNumber() getType() getState() getCurrentCustomer() getServiceEnd() getBreakEnd()
                        getOpenTime() printStatus() getLine().getCount() getLine().itemAt(i)      (Eyad / Ahmed)
    Customer            getId() getNumItems()                                                    (Khattab)
    CheckoutQueues      expressCount() holdingCount() getExpressInOrder(Customer** out, int max) (Khattab)
                        -> copies POINTERS of the waiting Express customers, best first
    Inventory/catalogue productCount() getAllProducts(Product** out, int max)  destroyAll()      (Kareem)
    Product             getId() getName() getStock()
    TransactionManager  getCount() getRevenue() getRecent(Transaction** out, int max) destroyAll()  (Esmail)
                        getRecent = newest first
    Transaction         getNumber() getCustomerId() getCounterNumber() getBillTotal()
    CustomerRegistry    destroyAll()                                                             (Ahmed / Khattab)
    EventList           destroyAll()                                                             (Shahin)
    Every destroyAll() deletes what that class OWNS, empties itself, returns how many it deleted.
    Everything else only holds pointers and must NOT delete them (see the table in Cleanup.h).

GUI SETUP (CMU graphics library, as in the course template)
    1. Copy the course's CMUgraphicsLib folder into the project folder and set it up exactly like the template
       (include path + linking its .lib).
    2. In GuiConfig.h remove the two slashes in front of  // #define USE_GUI   (or define USE_GUI in the project settings).
    3. Rebuild. If the compiler complains about a CMU call, fix it ONLY in GuiCanvas.cpp (about 10 calls: window,
       ChangeTitle, SetBuffering, SetBrush, SetPen, DrawRectangle, DrawString, UpdateBuffer, GetMouseClick).
    The GUI was tested on an imitation of the library (testing_only/), NOT on the real CMU library.
    Mention in the README you submit: "GUI uses the CMU graphics library for drawing only."

LEAK CHECK
    Visual Studio, Debug build: run once; at the end the Output window prints "Detected memory leaks!" only if something
    was not deleted. Linux/Mac: valgrind --leak-check=full ./program   or build with -fsanitize=address.
