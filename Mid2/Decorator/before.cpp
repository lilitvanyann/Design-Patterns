class Coffee {
public:
    virtual double cost() const { return 500; }
    virtual ~Coffee() = default;
};
class CoffeeWithMilk : public Coffee {
    double cost() const override { return 500 + 150; }
};
class CoffeeWithSugar : public Coffee {
    double cost() const override { return 500 + 50; }
};
class CoffeeWithMilkAndSugar : public Coffee {
    double cost() const override { return 500 + 150 + 50; }
};
