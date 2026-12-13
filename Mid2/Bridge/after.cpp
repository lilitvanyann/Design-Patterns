#include <iostream>
#include <string>

// Implementation. Low-level
class IChannel {
public:
    virtual void deliver(const std::string& text) = 0;
    virtual ~IChannel() = default;
};

class EmailChannel : public IChannel {
public:
    void deliver(const std::string& text) override {
        std::cout << "[Email] " << text << "\n";
    }
};

class SmsChannel : public IChannel {
public:
    void deliver(const std::string& text) override {
        std::cout << "[SMS] " << text << "\n";
    }
};

// Abstraction
class Notification {
protected:
    IChannel* channel;                       //  Bridge
public:
    explicit Notification(IChannel* c) : channel(c) {}
    virtual ~Notification() = default;
    virtual void send(const std::string& text) = 0;
    void setChannel(IChannel* c) { channel = c; }
};

// RefinedAbstraction
class PlainNotification : public Notification {
public:
    using Notification::Notification;
    void send(const std::string& text) override {
        channel->deliver(text);
    }
};

class UrgentNotification : public Notification {
public:
    using Notification::Notification;
    void send(const std::string& text) override {
        channel->deliver("URGENT! " + text);
    }
};

int main() {
    EmailChannel email;
    SmsChannel sms;

    PlainNotification a(&email);
    a.send("Meeting at 10");

    UrgentNotification b(&sms);
    b.send("Server is down");

    b.setChannel(&email);                    
    b.send("Server is still down");
}
