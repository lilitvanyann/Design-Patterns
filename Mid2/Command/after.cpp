class ICommand {
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual ~ICommand() = default;
};

class LightOnCommand : public ICommand {
    Light& light;
public:
    explicit LightOnCommand(Light& l) : light(l) {}
    void execute() override { light.on(); }
    void undo() override    { light.off(); }
};
class LightOffCommand : public ICommand {
    Light& light;
public:
    explicit LightOffCommand(Light& l) : light(l) {}
    void execute() override { light.off(); }
    void undo() override    { light.on(); }
};

class Remote {
    ICommand* cmd = nullptr;
    std::vector<ICommand*> history;
public:
    void setCommand(ICommand* c) { cmd = c; }
    void press() {
        if (!cmd) return;
        cmd->execute();
        history.push_back(cmd);
    }
    void undo() {
        if (history.empty()) return;
        history.back()->undo();
        history.pop_back();
    }
};

int main() {
    Light light;
    LightOnCommand on(light);
    LightOffCommand off(light);
    Remote remote;
    remote.setCommand(&on);  remote.press();
    remote.setCommand(&off); remote.press();
    remote.undo();           // Light ON
}
