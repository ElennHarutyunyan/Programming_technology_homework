#include <iostream>
#include <string>

// 1. Target
class OldSystem {
public:
    virtual ~OldSystem() = default;
    virtual void doSomethingOld(int input) = 0;
};

// 2. Adaptee
class NewLibrary {
public:
    void doSomethingNew(const std::string& input) {
        std::cout << "Doing something new with: " << input << std::endl;
    }
};

// 3. Adapter 
class Adapter : public OldSystem {
private:
    NewLibrary newLibrary;

public:
    void doSomethingOld(int input) override {
        std::string convertedInput = std::to_string(input);
        newLibrary.doSomethingNew(convertedInput);
    }
};

// 4. Client
void runClient(OldSystem& system) {
    system.doSomethingOld(42);
}

int main() {
    Adapter adapter;
    runClient(adapter);
    return 0;
}