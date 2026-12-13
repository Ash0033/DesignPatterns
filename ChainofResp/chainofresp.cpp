#include <iostream>
using namespace std;

// Հիմնական Handler
class Handler {
protected:
    Handler* nextHandler;

public:
    Handler() {
        nextHandler = nullptr;
    }

    void setNext(Handler* next) {
        nextHandler = next;
    }

    virtual void handleRequest(int days) = 0;

    virtual ~Handler() = default;
};

// Manager
class Manager : public Handler {
public:
    void handleRequest(int days) override {
        if (days <= 3) {
            cout << "Manager approved " << days << " days" << endl;
        }
        else if (nextHandler) {
            nextHandler->handleRequest(days);
        }
    }
};

// Director
class Director : public Handler {
public:
    void handleRequest(int days) override {
        if (days <= 7) {
            cout << "Director approved " << days << " days" << endl;
        }
        else if (nextHandler) {
            nextHandler->handleRequest(days);
        }
    }
};

// CEO
class CEO : public Handler {
public:
    void handleRequest(int days) override {
        if (days <= 30) {
            cout << "CEO approved " << days << " days" << endl;
        }
        else {
            cout << "Request rejected!" << endl;
        }
    }
};

int main() {

    Manager manager;
    Director director;
    CEO ceo;

    manager.setNext(&director);
    director.setNext(&ceo);

    manager.handleRequest(2);
    manager.handleRequest(5);
    manager.handleRequest(10);
    manager.handleRequest(40);

    return 0;
}
