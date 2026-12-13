class IBeverage {
public:
    virtual double cost() const = 0;
    virtual std::string name() const = 0;
    virtual ~IBeverage() = default;
};
class Coffee : public IBeverage {
public:
    double cost() const override { return 500; }
    std::string name() const override { return "Coffee"; }
};
class AddOn : public IBeverage {          // Decorator base
protected:
    const IBeverage& inner;
public:
    explicit AddOn(const IBeverage& b) : inner(b) {}
};
class Milk : public AddOn {
public:
    using AddOn::AddOn;
    double cost() const override { return inner.cost() + 150; }
    std::string name() const override { return inner.name() + " + milk"; }
};
class Sugar : public AddOn {
public:
    using AddOn::AddOn;
    double cost() const override { return inner.cost() + 50; }
    std::string name() const override { return inner.name() + " + sugar"; }
};

int main() {
    Coffee c; Milk m(c); Sugar s(m);
    std::cout << s.name() << " = " << s.cost() << " AMD\n";
}
