#ifndef STATISTICS_H
#define STATISTICS_H

// Raw counters for the final statistics section of the output file.
// (Filled during checkpoint 2; averages / percentages are computed when printing.)
class Statistics
{
private:
    int totalCustomers, regularCustomers, expressCustomers;
    int served, unserved, left;
    int autoEscalated;
    int transactionsCreated, transactionsUndone;
    long totalRevenue;
    int rejectedUnits;
    long waitSum, serviceSum;       // over served customers

public:
    Statistics()
        : totalCustomers(0), regularCustomers(0), expressCustomers(0), served(0), unserved(0),
          left(0), autoEscalated(0), transactionsCreated(0), transactionsUndone(0),
          totalRevenue(0), rejectedUnits(0), waitSum(0), serviceSum(0) {}

    void addCheckIn(bool express) { totalCustomers++; if (express) expressCustomers++; else regularCustomers++; }
   
    void addServed(int wait, int service) { served++; waitSum += wait; serviceSum += service; }
    
    void addUnserved() { unserved++; }
    
    void addLeft() { left++; }
    
    void addAutoEscalated() { autoEscalated++; }
    
    void addTransaction(int total) { transactionsCreated++; totalRevenue += total; }
    
    void addUndo(int total) { transactionsUndone++; totalRevenue -= total; }
    
    void addRejectedUnits(int n) { rejectedUnits += n; }

    int getTotalCustomers() const { return totalCustomers; }
    
    int getRegularCustomers() const { return regularCustomers; }
    
    int getExpressCustomers() const { return expressCustomers; }
    
    int getServed() const { return served; }
    
    int getUnserved() const { return unserved; }
    
    int getLeft() const { return left; }
    
    int getAutoEscalated() const { return autoEscalated; }
    
    int getTransactionsCreated() const { return transactionsCreated; }
    
    int getTransactionsUndone() const { return transactionsUndone; }
    
    long getRevenue() const { return totalRevenue; }
    
    int getRejectedUnits() const { return rejectedUnits; }
    
    double getAverageWait() const { return served ? (double)waitSum / served : 0.0; }
    
    double getAverageService() const { return served ? (double)serviceSum / served : 0.0; }
    
    double getAutoEscalatedPercent() const { return regularCustomers ? 100.0 * autoEscalated / regularCustomers : 0.0; }
};

#endif
