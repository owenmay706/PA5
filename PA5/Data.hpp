#pragma once

class Data {
private:
    int customerNumber;
    int serviceTime;  
    int totalTime;     // time spent in system so far

public:
    Data(int custNum, int servTime)
        : customerNumber(custNum), serviceTime(servTime), totalTime(0) {
    }

    int getCustomerNumber() const { return customerNumber; }
    int getServiceTime() const { return serviceTime; }
    int getTotalTime() const { return totalTime; }
    void incrementTotalTime() { totalTime++; }
};