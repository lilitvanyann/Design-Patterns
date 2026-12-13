class Display { public: void show(double t) { std::cout << "Display: " << t << "\n"; } };
class Alarm   { public: void check(double t) { if (t > 40) std::cout << "ALARM!\n"; } };

class TemperatureSensor {
    Display& display;
    Alarm& alarm;
public:
    TemperatureSensor(Display& d, Alarm& a) : display(d), alarm(a) {}
    void setTemperature(double t) {
        display.show(t);
        alarm.check(t);       
    }
};
