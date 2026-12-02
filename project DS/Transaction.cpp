#include "Transaction.h"

Transaction::Transaction(int number, Customer* customer, int counterNumber, int finishTime)
    : number(number), customer(customer), counterNumber(counterNumber),
      finishTime(finishTime), total(0), lines(4)
{
}

void Transaction::addLine(int productId, int quantity, int unitPrice)
{
    lines.add(TransactionLine(productId, quantity, unitPrice));
    total += quantity * unitPrice;          // Bill Total = sum(accepted qty * unit price)
}
