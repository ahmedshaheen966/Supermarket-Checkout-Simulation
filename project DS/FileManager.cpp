#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <cstdlib>

bool FileManager::isValidInt(const std::string& token, int& outVal) {
    if (token.empty()) return false;
    size_t start = 0;
    if (token[0] == '-' || token[0] == '+') {
        if (token.size() == 1) return false;
        start = 1;
    }
    for (size_t i = start; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') return false;
    }
    outVal = std::atoi(token.c_str());
    return true;
}

void FileManager::freeEventCarts(LinkedQueue<EventData*>& eventsQueue) {
    while (!eventsQueue.isEmpty()) {
        EventData* ev = eventsQueue.front();
        eventsQueue.dequeue();
        if (ev != nullptr) {
            delete[] ev->cart;
            delete ev;
        }
    }
}

bool FileManager::loadInputFile(
    const std::string& filePath,
    SimulationConfig& config,
    DynamicArray<CheckoutCounter*>& counters,
    DynamicArray<Product*>& initialProducts,
    LinkedQueue<EventData*>& eventsQueue
) {
    std::ifstream inFile(filePath.c_str());
    if (!inFile.is_open()) {
        std::cerr << "[Error] Cannot open input file: " << filePath << "\n";
        return false;
    }

    std::string line;
    int lineNumber = 0;

    auto nextNonEmptyLine = [&](std::string& outLine) -> bool {
        while (std::getline(inFile, outLine)) {
            ++lineNumber;

            // Remove UTF-8 BOM if present at the very beginning of the file
            if (lineNumber == 1 && outLine.size() >= 3 &&
                static_cast<unsigned char>(outLine[0]) == 0xEF &&
                static_cast<unsigned char>(outLine[1]) == 0xBB &&
                static_cast<unsigned char>(outLine[2]) == 0xBF) {
                outLine.erase(0, 3);
            }

            size_t first = outLine.find_first_not_of(" \t\r\n");
            if (first == std::string::npos) continue;

            size_t last = outLine.find_last_not_of(" \t\r\n");
            outLine = outLine.substr(first, last - first + 1);

            if (outLine.size() >= 2 && outLine[0] == '/' && outLine[1] == '/') continue;
            return true;
        }
        return false;
        };

    // 1. First line: N PAY BAG PE PS
    if (!nextNonEmptyLine(line)) {
        std::cerr << "[Error] Missing header line (N PAY BAG PE PS).\n";
        return false;
    }
    {
        std::istringstream iss(line);
        std::string t1, t2, t3, t4, t5, extra;
        if (!(iss >> t1 >> t2 >> t3 >> t4 >> t5) || (iss >> extra) ||
            !isValidInt(t1, config.numCounters) ||
            !isValidInt(t2, config.payDuration) ||
            !isValidInt(t3, config.bagDuration) ||
            !isValidInt(t4, config.expressPerItem) ||
            !isValidInt(t5, config.standardPerItem)) {
            std::cerr << "[Error] Invalid header format at line " << lineNumber << ".\n";
            return false;
        }
        if (config.numCounters <= 0 || config.payDuration < 0 ||
            config.bagDuration < 0 || config.expressPerItem <= 0 ||
            config.standardPerItem <= 0) {
            std::cerr << "[Error] Invalid timing/counter values at line " << lineNumber << ".\n";
            return false;
        }
    }

    // 2. Next N lines: TYP OT BA BD
    for (int i = 0; i < config.numCounters; ++i) {
        if (!nextNonEmptyLine(line)) {
            std::cerr << "[Error] Unexpected EOF while reading counter #" << (i + 1) << ".\n";
            return false;
        }
        std::istringstream iss(line);
        std::string typStr, otStr, baStr, bdStr, extra;
        int ot = 0, ba = 0, bd = 0;
        if (!(iss >> typStr >> otStr >> baStr >> bdStr) || (iss >> extra) ||
            typStr.size() != 1 ||
            (typStr[0] != 'E' && typStr[0] != 'S') ||
            !isValidInt(otStr, ot) || !isValidInt(baStr, ba) || !isValidInt(bdStr, bd) ||
            ot < 0 || ba <= 0 || bd < 0) {
            std::cerr << "[Error] Invalid counter data at line " << lineNumber << ".\n";
            return false;
        }
        CheckoutCounter* counter = new CheckoutCounter(i + 1, typStr[0], ot, ba, bd);
        counters.pushBack(counter);
    }

    // 3. AutoE
    if (!nextNonEmptyLine(line)) {
        std::cerr << "[Error] Missing AutoE line.\n";
        return false;
    }
    {
        std::istringstream iss(line);
        std::string autoEStr, extra;
        if (!(iss >> autoEStr) || (iss >> extra) ||
            !isValidInt(autoEStr, config.autoEscalateLimit) ||
            config.autoEscalateLimit < 0) {
            std::cerr << "[Error] Invalid AutoE value at line " << lineNumber << ".\n";
            return false;
        }
    }

    // 4. P (initial products count)
    if (!nextNonEmptyLine(line)) {
        std::cerr << "[Error] Missing initial products count P.\n";
        return false;
    }
    {
        std::istringstream iss(line);
        std::string pStr, extra;
        if (!(iss >> pStr) || (iss >> extra) ||
            !isValidInt(pStr, config.initialProductsCount) ||
            config.initialProductsCount < 0) {
            std::cerr << "[Error] Invalid products count P at line " << lineNumber << ".\n";
            return false;
        }
    }

    // 5. P product lines: PID NAME CATEGORY PRICE STOCK
    for (int i = 0; i < config.initialProductsCount; ++i) {
        if (!nextNonEmptyLine(line)) {
            std::cerr << "[Error] Unexpected EOF while reading product #" << (i + 1) << ".\n";
            return false;
        }
        std::istringstream iss(line);
        std::string pidStr, name, category, priceStr, stockStr, extra;
        int pid = 0, price = 0, stock = 0;
        if (!(iss >> pidStr >> name >> category >> priceStr >> stockStr) || (iss >> extra) ||
            !isValidInt(pidStr, pid) || !isValidInt(priceStr, price) || !isValidInt(stockStr, stock) ||
            price <= 0 || stock < 0) {
            std::cerr << "[Error] Invalid product data at line " << lineNumber << ".\n";
            return false;
        }
        Product* prod = new Product(pid, name, category, price, stock);
        initialProducts.pushBack(prod);
    }

    // 6. M (events count)
    if (!nextNonEmptyLine(line)) {
        std::cerr << "[Error] Missing events count M.\n";
        return false;
    }
    {
        std::istringstream iss(line);
        std::string mStr, extra;
        if (!(iss >> mStr) || (iss >> extra) ||
            !isValidInt(mStr, config.eventsCount) ||
            config.eventsCount < 0) {
            std::cerr << "[Error] Invalid events count M at line " << lineNumber << ".\n";
            return false;
        }
    }

    // 7. M event lines
    int prevTs = -1;
    for (int i = 0; i < config.eventsCount; ++i) {
        if (!nextNonEmptyLine(line)) {
            std::cerr << "[Error] Unexpected EOF while reading event #" << (i + 1) << ".\n";
            freeEventCarts(eventsQueue);
            return false;
        }

        std::istringstream iss(line);
        std::string evTypeStr;
        if (!(iss >> evTypeStr) || evTypeStr.size() != 1) {
            std::cerr << "[Error] Invalid event type at line " << lineNumber << ": [" << line << "]\n";
            freeEventCarts(eventsQueue);
            return false;
        }

        char evType = evTypeStr[0];
        int ts = 0;
        char cType = '\0';
        int custId = 0;
        int k = 0;

        if (evType == 'C') {
            // Format in sample: C R 3 1 2 101 2 102 1  (TYPE CUST_TYPE TS ID K ...)
            std::string cTypeStr, tsStr, idStr, kStr;
            if (!(iss >> cTypeStr >> tsStr >> idStr >> kStr) ||
                cTypeStr.size() != 1 || (cTypeStr[0] != 'R' && cTypeStr[0] != 'E') ||
                !isValidInt(tsStr, ts) || ts < 0 ||
                !isValidInt(idStr, custId) ||
                !isValidInt(kStr, k) || k <= 0) {
                std::cerr << "[Error] Invalid C event header at line " << lineNumber << ": [" << line << "]\n";
                freeEventCarts(eventsQueue);
                return false;
            }
            cType = cTypeStr[0];
        }
        else {
            // Format for other events: TYPE TS ...
            std::string tsStr;
            if (!(iss >> tsStr) || !isValidInt(tsStr, ts) || ts < 0) {
                std::cerr << "[Error] Invalid event header at line " << lineNumber << ": [" << line << "]\n";
                freeEventCarts(eventsQueue);
                return false;
            }
        }

        if (prevTs != -1 && ts < prevTs) {
            std::cerr << "[Error] Events not sorted by timestamp at line " << lineNumber << ": [" << line << "]\n";
            freeEventCarts(eventsQueue);
            return false;
        }
        prevTs = ts;

        EventData* ev = new EventData();
        ev->type = evType;
        ev->timestamp = ts;

        if (ev->type == 'C') {
            ev->customerType = cType;
            ev->customerId = custId;
            ev->cartCount = k;
            ev->cart = new CartLine[k];

            for (int j = 0; j < k; ++j) {
                std::string pIdStr, qStr;
                int pId = 0, qty = 0;
                if (!(iss >> pIdStr >> qStr) || !isValidInt(pIdStr, pId) || !isValidInt(qStr, qty) || qty <= 0) {
                    std::cerr << "[Error] Invalid cart pair in C event at line " << lineNumber << ".\n";
                    delete ev;
                    freeEventCarts(eventsQueue);
                    return false;
                }
                ev->cart[j].productId = pId;
                ev->cart[j].quantity = qty;
            }
            std::string extra;
            if (iss >> extra) {
                std::cerr << "[Error] Extra tokens in C event at line " << lineNumber << ".\n";
                delete ev;
                freeEventCarts(eventsQueue);
                return false;
            }
        }
        else if (ev->type == 'L' || ev->type == 'U') {
            std::string idStr, extra;
            if (!(iss >> idStr) || (iss >> extra) || !isValidInt(idStr, ev->customerId)) {
                std::cerr << "[Error] Invalid L/U event at line " << lineNumber << ".\n";
                delete ev;
                freeEventCarts(eventsQueue);
                return false;
            }
        }
        else if (ev->type == 'A') {
            std::string pidStr, priceStr, stockStr, extra;
            if (!(iss >> pidStr >> ev->name >> ev->category >> priceStr >> stockStr) || (iss >> extra) ||
                !isValidInt(pidStr, ev->productId) ||
                !isValidInt(priceStr, ev->price) ||
                !isValidInt(stockStr, ev->stock) ||
                ev->price <= 0 || ev->stock < 0) {
                std::cerr << "[Error] Invalid A event at line " << lineNumber << ".\n";
                delete ev;
                freeEventCarts(eventsQueue);
                return false;
            }
        }
        else if (ev->type == 'D' || ev->type == 'F') {
            std::string pidStr, extra;
            if (!(iss >> pidStr) || (iss >> extra) || !isValidInt(pidStr, ev->productId)) {
                std::cerr << "[Error] Invalid D/F event at line " << lineNumber << ".\n";
                delete ev;
                freeEventCarts(eventsQueue);
                return false;
            }
        }
        else if (ev->type == 'M') {
            std::string pidStr, priceStr, stockStr, extra;
            if (!(iss >> pidStr >> priceStr >> stockStr) || (iss >> extra) ||
                !isValidInt(pidStr, ev->productId) ||
                !isValidInt(priceStr, ev->price) ||
                !isValidInt(stockStr, ev->stock) ||
                ev->price <= 0 || ev->stock < 0) {
                std::cerr << "[Error] Invalid M event at line " << lineNumber << ".\n";
                delete ev;
                freeEventCarts(eventsQueue);
                return false;
            }
        }
        else if (ev->type == 'R') {
            std::string pidStr, qtyStr, extra;
            if (!(iss >> pidStr >> qtyStr) || (iss >> extra) ||
                !isValidInt(pidStr, ev->productId) ||
                !isValidInt(qtyStr, ev->qty) ||
                ev->qty <= 0) {
                std::cerr << "[Error] Invalid R event at line " << lineNumber << ".\n";
                delete ev;
                freeEventCarts(eventsQueue);
                return false;
            }
        }
        else if (ev->type == 'G') {
            std::string extra;
            if (!(iss >> ev->name) || (iss >> extra)) {
                std::cerr << "[Error] Invalid G event at line " << lineNumber << ".\n";
                delete ev;
                freeEventCarts(eventsQueue);
                return false;
            }
        }
        else if (ev->type == 'O') {
            std::string keyStr, ordStr, extra;
            if (!(iss >> keyStr >> ordStr) || (iss >> extra) ||
                keyStr.size() != 1 || ordStr.size() != 1 ||
                (keyStr[0] != 'P' && keyStr[0] != 'S') ||
                (ordStr[0] != 'A' && ordStr[0] != 'D')) {
                std::cerr << "[Error] Invalid O event at line " << lineNumber << ".\n";
                delete ev;
                freeEventCarts(eventsQueue);
                return false;
            }
            ev->sortKey = keyStr[0];
            ev->sortOrder = ordStr[0];
        }
        else if (ev->type == 'Z') {
            std::string extra;
            if (iss >> extra) {
                std::cerr << "[Error] Extra tokens in Z event at line " << lineNumber << ".\n";
                delete ev;
                freeEventCarts(eventsQueue);
                return false;
            }
        }
        else {
            std::cerr << "[Error] Unknown event type '" << ev->type << "' at line " << lineNumber << ".\n";
            delete ev;
            freeEventCarts(eventsQueue);
            return false;
        }

        eventsQueue.enqueue(ev);
    }

    return true;
}