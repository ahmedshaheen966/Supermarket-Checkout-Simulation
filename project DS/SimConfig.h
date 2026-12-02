#ifndef SIM_CONFIG_H
#define SIM_CONFIG_H

// The constants loaded from line 1 and the AutoE line of the input file.
class SimConfig
{
private:
    int payDuration;        // PAY
    int bagDuration;        // BAG
    int expressPerItem;     // PE
    int standardPerItem;    // PS
    int autoEscalateLimit;  // AutoE

public:
    SimConfig() : payDuration(0), bagDuration(0), expressPerItem(0), standardPerItem(0), autoEscalateLimit(0) {}

    void setDurations(int pay, int bag, int pe, int ps)
    {
        payDuration = pay; bagDuration = bag; expressPerItem = pe; standardPerItem = ps;
    }
    void setAutoEscalateLimit(int v) { autoEscalateLimit = v; }

    int getPay() const { return payDuration; }
    int getBag() const { return bagDuration; }
    int getPerItemExpress() const { return expressPerItem; }
    int getPerItemStandard() const { return standardPerItem; }
    int getAutoEscalateLimit() const { return autoEscalateLimit; }
};

#endif
