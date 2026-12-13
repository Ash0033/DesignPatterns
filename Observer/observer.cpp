#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Observer ինտերֆեյս
class IObserver {
public:
    virtual void update(string message) = 0;
    virtual ~IObserver() = default;
};

// Subject ինտերֆեյս
class ISubject {
public:
    virtual void subscribe(IObserver* observer) = 0;
    virtual void unsubscribe(IObserver* observer) = 0;
    virtual void notify(string message) = 0;
    virtual ~ISubject() = default;
};

// YouTube Channel
class YouTubeChannel : public ISubject {
private:
    vector<IObserver*> observers;

public:
    void subscribe(IObserver* observer) override {
        observers.push_back(observer);
    }

    void unsubscribe(IObserver* observer) override {
        for (auto it = observers.begin(); it != observers.end(); ++it) {
            if (*it == observer) {
                observers.erase(it);
                break;
            }
        }
    }

    void notify(string message) override {
        for (IObserver* observer : observers) {
            observer->update(message);
        }
    }

    void uploadVideo(string videoName) {
        cout << "New video uploaded: " << videoName << endl;
        notify(videoName);
    }
};

// Բաժանորդ
class Subscriber : public IObserver {
private:
    string name;

public:
    Subscriber(string n) {
        name = n;
    }

    void update(string message) override {
        cout << name << " received notification: "
             << message << endl;
    }
};

int main() {

    YouTubeChannel channel;

    Subscriber user1("Aram");
    Subscriber user2("Ani");
    Subscriber user3("Karen");

    channel.subscribe(&user1);
    channel.subscribe(&user2);
    channel.subscribe(&user3);

    channel.uploadVideo("C++ Design Patterns");

    cout << endl;

    channel.unsubscribe(&user2);

    channel.uploadVideo("Observer Pattern");

    return 0;
}
