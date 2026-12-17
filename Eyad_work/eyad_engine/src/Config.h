// Config.h  --  Eyad (Engine) -- T6c
//
// Holds the constants from the FIRST lines of the input file ("Utilities" in the
// requirements) so that nobody needs a global variable to reach them:
//
//     line 1 :  N  PAY  BAG  PE  PS
//     later  :  AutoE          (comes after the N counter lines)
//
// The Loader (Shahin, T8) creates ONE Config and fills it while reading the file;
// everybody else only reads it (const Config&).
//
//   Service Time = PAY + BAG + ( AcceptedItems x per-item duration of the counter )
// The formula lives here (serviceTime) so it exists in exactly one place.
#ifndef CONFIG_H
#define CONFIG_H

#include "CounterTypes.h"

class Config {
private:
    int counterCount;       // N
    int paymentDuration;    // PAY
    int baggingDuration;    // BAG
    int expressPerItem;     // PE
    int standardPerItem;    // PS
    int autoEscalateAfter;  // AutoE

public:
    Config()
        : counterCount(0), paymentDuration(0), baggingDuration(0),
          expressPerItem(0), standardPerItem(0), autoEscalateAfter(0) {}

    // ---- setters: used by the Loader only ----
    void setCounterCount(int n)       { counterCount = n; }
    void setDurations(int pay, int bag, int pe, int ps) {
        paymentDuration = pay;
        baggingDuration = bag;
        expressPerItem  = pe;
        standardPerItem = ps;
    }
    void setAutoEscalateAfter(int a)  { autoEscalateAfter = a; }

    // ---- getters ----
    int getCounterCount() const       { return counterCount; }
    int getPaymentDuration() const    { return paymentDuration; }
    int getBaggingDuration() const    { return baggingDuration; }
    int getExpressPerItem() const     { return expressPerItem; }
    int getStandardPerItem() const    { return standardPerItem; }
    int getAutoEscalateAfter() const  { return autoEscalateAfter; }

    // Per-item scanning time of a counter type.
    int perItemDuration(CounterType type) const {
        return (type == EXPRESS_COUNTER) ? expressPerItem : standardPerItem;
    }

    // Service Time = PAY + BAG + acceptedItems * perItem
    int serviceTime(CounterType type, int acceptedItems) const {
        return paymentDuration + baggingDuration
             + acceptedItems * perItemDuration(type);
    }
};

#endif
