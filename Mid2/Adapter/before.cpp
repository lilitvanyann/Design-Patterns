#include <iostream>
#include <string>
#include <ctime>

// our logger
class ConsoleLogger {
public:
    void log(const std::string& message) {
        std::cout << "[LOG] " << message << "\n";
    }
};

cclass ThirdPartyFileWriter {
public:
    void writeEntry(int level, const char* text, long timestamp) {
        std::cout << "[FILE] level=" << level
                  << " t=" << timestamp << " " << text << "\n";
    }
};

// Client
class OrderService {
    ConsoleLogger* consoleLogger;
    ThirdPartyFileWriter* fileWriter;
    bool useFile;
public:
    OrderService(ConsoleLogger* c, ThirdPartyFileWriter* f, bool useFile)
        : consoleLogger(c), fileWriter(f), useFile(useFile) {}

    void placeOrder() {
        if (useFile) fileWriter->writeEntry(1, "Order placed", std::time(nullptr));
        else         consoleLogger->log("Order placed");
    }

    void cancelOrder() {
        if (useFile) fileWriter->writeEntry(2, "Order canceled", std::time(nullptr));
        else         consoleLogger->log("Order canceled");
    }
};

int main() {
    ConsoleLogger console;
    ThirdPartyFileWriter file;
    OrderService service(&console, &file, true);
    service.placeOrder();
    service.cancelOrder();
}
