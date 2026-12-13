#include <iostream>
using namespace std;

// Receiver
class TV {
public:
    void turnOn() {
        cout << "TV is ON" << endl;
    }

    void turnOff() {
        cout << "TV is OFF" << endl;
    }
};

// Command interface
class ICommand {
public:
    virtual void execute() = 0;
    virtual ~ICommand() = default;
};

// Concrete Command 1
class TurnOnCommand : public ICommand {
private:
    TV* tv;

public:
    TurnOnCommand(TV* t) {
        tv = t;
    }

    void execute() override {
        tv->turnOn();
    }
};

// Concrete Command 2
class TurnOffCommand : public ICommand {
private:
    TV* tv;

public:
    TurnOffCommand(TV* t) {
        tv = t;
    }

    void execute() override {
        tv->turnOff();
    }
};

// Invoker
class RemoteControl {
private:
    ICommand* command;

public:
    void setCommand(ICommand* c) {
        command = c;
    }

    void pressButton() {
        if (command) {
            command->execute();
        }
    }
};

int main() {

    TV tv;

    TurnOnCommand turnOn(&tv);
    TurnOffCommand turnOff(&tv);

    RemoteControl remote;

    remote.setCommand(&turnOn);
    remote.pressButton();

    remote.setCommand(&turnOff);
    remote.pressButton();

    return 0;
}
