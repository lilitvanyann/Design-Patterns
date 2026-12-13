#include <iostream>
#include <string>

class Notification {
public:
    virtual void send(const std::string& text) = 0;
    virtual ~Notification() = default;
};

class PlainEmail : public Notification {
public:
    void send(const std::string& text) override {
        std::cout << "[Email] " << text << "\n";
    }
};

class UrgentEmail : public Notification {
public:
    void send(const std::string& text) override {
        std::cout << "[Email] URGENT! " << text << "\n";
    }
};

class PlainSms : public Notification {
public:
    void send(const std::string& text) override {
        std::cout << "[SMS] " << text << "\n";
    }
};

class UrgentSms : public Notification {
public:
    void send(const std::string& text) override {
        std::cout << "[SMS] URGENT! " << text << "\n";
    }
};

int main() {
    UrgentSms n;
    n.send("Server is down");
}
