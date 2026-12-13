#include <iostream>
using namespace std;

// Հիմնական ինտերֆեյս
class ICoffee {
public:
    virtual void makeCoffee() = 0;
    virtual ~ICoffee() = default;
};

// Սովորական սուրճ
class SimpleCoffee : public ICoffee {
public:
    void makeCoffee() override {
        cout << "Simple Coffee";
    }
};

// Decorator-ի հիմնական դաս
class CoffeeDecorator : public ICoffee {
protected:
    ICoffee* coffee;

public:
    CoffeeDecorator(ICoffee* c) {
        coffee = c;
    }
};

// Կաթ ավելացնող Decorator
class MilkDecorator : public CoffeeDecorator {
public:
    MilkDecorator(ICoffee* c) : CoffeeDecorator(c) {}

    void makeCoffee() override {
        coffee->makeCoffee();
        cout << " + Milk";
    }
};

// Շոկոլադ ավելացնող Decorator
class ChocolateDecorator : public CoffeeDecorator {
public:
    ChocolateDecorator(ICoffee* c) : CoffeeDecorator(c) {}

    void makeCoffee() override {
        coffee->makeCoffee();
        cout << " + Chocolate";
    }
};

int main() {

    ICoffee* coffee = new SimpleCoffee();

    coffee = new MilkDecorator(coffee);

    coffee = new ChocolateDecorator(coffee);

    coffee->makeCoffee();

    delete coffee;

    return 0;
}
