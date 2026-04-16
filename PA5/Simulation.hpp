#pragma once

#include "Queue.hpp"

class Simulation {
private:
    Queue expressLane;
    Queue normalLane;

    int time;
    int nextExpressArrival;
    int nextNormalArrival;
    int expressCustomerID;
    int normalCustomerID;

    int expressServiceTimeLeft;   // Remaining service time for current customer
    int normalServiceTimeLeft;

public:
    Simulation() {
        time = 0;
        expressCustomerID = 1;
        normalCustomerID = 1;
        expressServiceTimeLeft = 0;
        normalServiceTimeLeft = 0;

       

        nextExpressArrival = getRandom(1, 5);      // 1 to 5 minutes
        nextNormalArrival = getRandom(3, 8);       // 3 to 8 minutes
    }

    int getRandom(int min, int max) {
        return rand() % (max - min + 1) + min;
    }

    void runSimulation(int n) {
        while (time < n) {
            time++;

            // Everyone in both queues waits one more minute
            expressLane.incrementAllTimes();
            normalLane.incrementAllTimes();

            // Handle arrivals
            handleExpressArrival();
            handleNormalArrival();

            // Process service (serve front customer)
            processExpress();
            processNormal();

            // Print status every 10 minutes
            if (time % 10 == 0) {
                std::cout << "\n--- Minute " << time << " ---\n";
                std::cout << "Express Lane:\n";
                expressLane.printQueue();
                std::cout << "\nNormal Lane:\n";
                normalLane.printQueue();
                std::cout << std::endl;
            }
        }
    }

private:
    void handleExpressArrival() {
        if (time == nextExpressArrival) {
            int serviceTime = getRandom(1, 5);
            Data newCustomer(expressCustomerID++, serviceTime);

            expressLane.enqueue(newCustomer);

            std::cout << "Express customer " << (expressCustomerID - 1)
                << " arrived at time " << time << std::endl;

            nextExpressArrival = time + getRandom(1, 5);

            // If express lane server is idle, start serving immediately
            if (expressServiceTimeLeft == 0 && !expressLane.isEmpty()) {
                expressServiceTimeLeft = expressLane.peek()->getServiceTime();
            }
        }
    }

    void handleNormalArrival() {
        if (time == nextNormalArrival) {
            int serviceTime = getRandom(3, 8);
            Data newCustomer(normalCustomerID++, serviceTime);

            normalLane.enqueue(newCustomer);

            std::cout << "Normal customer " << (normalCustomerID - 1)
                << " arrived at time " << time << std::endl;

            nextNormalArrival = time + getRandom(3, 8);

            // If normal lane server is idle, start serving immediately
            if (normalServiceTimeLeft == 0 && !normalLane.isEmpty()) {
                normalServiceTimeLeft = normalLane.peek()->getServiceTime();
            }
        }
    }

    void processExpress() {
        if (expressLane.isEmpty()) return;

        expressServiceTimeLeft--;

        if (expressServiceTimeLeft <= 0) {
            Data* done = expressLane.dequeue();

            std::cout << "Express customer " << done->getCustomerNumber()
                << " finished in " << done->getTotalTime()
                << " minutes\n";

            delete done;

            // Start next customer if any
            if (!expressLane.isEmpty()) {
                expressServiceTimeLeft = expressLane.peek()->getServiceTime();
            }
            else {
                expressServiceTimeLeft = 0;
            }
        }
    }

    void processNormal() {
        if (normalLane.isEmpty()) return;

        normalServiceTimeLeft--;

        if (normalServiceTimeLeft <= 0) {
            Data* done = normalLane.dequeue();

            std::cout << "Normal customer " << done->getCustomerNumber()
                << " finished in " << done->getTotalTime()
                << " minutes\n";

            delete done;

            // Start next customer if any
            if (!normalLane.isEmpty()) {
                normalServiceTimeLeft = normalLane.peek()->getServiceTime();
            }
            else {
                normalServiceTimeLeft = 0;
            }
        }
    }
};