class IObserver {
public:
    virtual void update(double temp) = 0;
    virtual ~IObserver() = default;
};

class TemperatureSensor {                 // Subject
    std::vector<IObserver*> observers;
public:
    void subscribe(IObserver* o) { observers.push_back(o); }
    void unsubscribe(IObserver* o) {
        observers.erase(std::remove(observers.begin(), observers.end(), o),
                        observers.end());
    }
    void setTemperature(double t) {
        for (auto* o : observers) o->update(t);
    }
};

class Display : public IObserver {
public:
    void update(double t) override { std::cout << "Display: " << t << "\n"; }
};
class Alarm : public IObserver {
public:
    void update(double t) override { if (t > 40) std::cout << "ALARM!\n"; }
};

int main() {
    TemperatureSensor sensor;
    Display d; Alarm a;
    sensor.subscribe(&d);
    sensor.subscribe(&a);
    sensor.setTemperature(45);
    sensor.unsubscribe(&a);
    sensor.setTemperature(50);
}
