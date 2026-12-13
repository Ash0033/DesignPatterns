#include <iostream>
using namespace std;

// Implementation interface
class IDevice {
public:
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual ~IDevice() = default;
};

// Concrete Implementation 1
class TV : public IDevice {
public:
    void turnOn() override {
        cout << "TV is ON" << endl;
    }

    void turnOff() override {
        cout << "TV is OFF" << endl;
    }
};

// Concrete Implementation 2
class Radio : public IDevice {
public:
    void turnOn() override {
        cout << "Radio is ON" << endl;
    }

    void turnOff() override {
        cout << "Radio is OFF" << endl;
    }
};

// Abstraction
class Remote {
protected:
    IDevice* device;

public:
    Remote(IDevice* d) {
        device = d;
    }

    virtual void turnOn() {
        device->turnOn();
    }

    virtual void turnOff() {
        device->turnOff();
    }

    virtual ~Remote() = default;
};

// Refined Abstraction
class AdvancedRemote : public Remote {
public:
    AdvancedRemote(IDevice* d) : Remote(d) {}

    void mute() {
        cout << "Device is muted" << endl;
    }
};

int main() {

    TV tv;
    Radio radio;

    Remote* remote1 = new Remote(&tv);
    remote1->turnOn();
    remote1->turnOff();

    Remote* remote2 = new Remote(&radio);
    remote2->turnOn();
    remote2->turnOff();

    AdvancedRemote* remote3 = new AdvancedRemote(&tv);
    remote3->mute();

    delete remote1;
    delete remote2;
    delete remote3;

    return 0;
}
