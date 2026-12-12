#include <iostream>
#include <string>
#include <ctime>

// Target
class ILogger {
public:
    virtual void log(const std::string& message) = 0;
    virtual ~ILogger() = default;
};

class ConsoleLogger : public ILogger {
public:
    void log(const std::string& message) override {
        std::cout << "[LOG] " << message << "\n";
    }
};

// Adaptee.
class ThirdPartyFileWriter {
public:
    void writeEntry(int level, const char* text, long timestamp) {
        std::cout << "[FILE] level=" << level
                  << " t=" << timestamp << " " << text << "\n";
    }
};

// Adapter
class FileLoggerAdapter : public ILogger {
    ThirdPartyFileWriter& writer;
public:
    explicit FileLoggerAdapter(ThirdPartyFileWriter& w) : writer(w) {}

    void log(const std::string& message) override {
        writer.writeEntry(1, message.c_str(), std::time(nullptr));
    }
};

// Client
class OrderService {
    ILogger& logger;
public:
    explicit OrderService(ILogger& l) : logger(l) {}
    void placeOrder()  { logger.log("Order placed"); }
    void cancelOrder() { logger.log("Order canceled"); }
};

int main() {
    ConsoleLogger console;
    ThirdPartyFileWriter file;
    FileLoggerAdapter fileAdapter(file);

    OrderService a(console);
    OrderService b(fileAdapter);
    a.placeOrder();
    b.cancelOrder();
}
