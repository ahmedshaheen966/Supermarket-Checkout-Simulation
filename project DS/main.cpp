// Checkpoint 1 driver: loads an input file into the data structures and prints a summary
// to the console so the loaded data can be checked. No output file is produced.
#include <iostream>
#include "FileLoader.h"
#include "SimulationData.h"
#include "Sorting.h"

static const char* counterTypeName(CounterType t) { return t == COUNTER_EXPRESS ? "Express" : "Standard"; }

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    SimulationData data;
    if (!FileLoader::load(argv[1], data))
        return 1;

    const SimConfig& cfg = data.getConfig();
    std::cout << "PAY=" << cfg.getPay() << " BAG=" << cfg.getBag()
              << " PE=" << cfg.getPerItemExpress() << " PS=" << cfg.getPerItemStandard()
              << " AutoE=" << cfg.getAutoEscalateLimit() << "\n";

    std::cout << "\nCounters (" << data.getCounters().size() << "):\n";
    for (int i = 0; i < data.getCounters().size(); i++)
    {
        Counter* c = data.getCounters()[i];
        std::cout << "  #" << c->getNumber() << " " << counterTypeName(c->getType())
                  << " open=" << c->getOpenTime() << " breakAfter=" << c->getBreakAfter()
                  << " breakDuration=" << c->getBreakDuration() << "\n";
    }

    std::cout << "\nCatalogue (" << data.getCatalogue().size() << " products, ascending ID):\n";
    data.getCatalogue().forEach([](Product* p)
    {
        std::cout << "  " << p->getId() << " " << p->getName() << " " << p->getCategory()
                  << " price=" << p->getPrice() << " stock=" << p->getStock() << "\n";
    });

    // Demonstrates the sort report: only an array of POINTERS is sorted.
    DynamicArray<Product*> view;
    data.getCatalogue().collectPointers(view);
    Sorting<Product*>::mergeSort(view, Product::priceAsc);
    std::cout << "\nSample sort report (price, ascending):\n";
    for (int i = 0; i < view.size(); i++)
        std::cout << "  " << view[i]->getId() << " " << view[i]->getName() << " " << view[i]->getPrice() << "\n";

    std::cout << "\nEvents (" << data.getEvents().size() << "):\n";
    data.getEvents().forEach([](Event* e)
    {
        std::cout << "  t=" << e->getTimestamp() << " type=" << e->getType();
        if (e->getType() == 'C')
        {
            Customer* c = e->getCustomer();
            std::cout << " customer " << c->getId() << (c->getType() == CUST_EXPRESS ? " (Express)" : " (Regular)")
                      << " items=" << c->getTotalItems() << " lines=" << c->getCartSize();
        }
        std::cout << "\n";
    });
    return 0;
}
