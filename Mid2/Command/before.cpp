class Light {
public:
    void on()  { std::cout << "Light ON\n"; }
    void off() { std::cout << "Light OFF\n"; }
};

class Remote {
    Light& light;
public:
    explicit Remote(Light& l) : light(l) {}
    void press(int button) {
        if (button == 1) light.on();
        else if (button == 2) light.off();   
    }
};
