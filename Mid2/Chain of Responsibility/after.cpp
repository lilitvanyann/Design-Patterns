class Handler {
    Handler* next = nullptr;
public:
    Handler* setNext(Handler* n) { next = n; return n; }
    void handle(double amount) {
        if (canHandle(amount)) process(amount);
        else if (next)         next->handle(amount);
        else std::cout << "Rejected\n";
    }
    virtual ~Handler() = default;
protected:
    virtual bool canHandle(double amount) const = 0;
    virtual void process(double amount) const = 0;
};

class TeamLead : public Handler {
protected:
    bool canHandle(double a) const override { return a <= 1000; }
    void process(double) const override { std::cout << "TeamLead approved\n"; }
};
class Manager : public Handler {
protected:
    bool canHandle(double a) const override { return a <= 5000; }
    void process(double) const override { std::cout << "Manager approved\n"; }
};
class Director : public Handler {
protected:
    bool canHandle(double a) const override { return a <= 20000; }
    void process(double) const override { std::cout << "Director approved\n"; }
};

int main() {
    TeamLead t; Manager m; Director d;
    t.setNext(&m)->setNext(&d);
    t.handle(300);     // TeamLead
    t.handle(3000);    // Manager
    t.handle(50000);   // Rejected
}
