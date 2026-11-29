#include <iostream>
#include <string>

// 1. Implementation 
class GUIPlatform {
public:
    virtual ~GUIPlatform() = default;
    virtual void createWindow(const std::string& title) = 0;
    virtual void renderButton(const std::string& label) = 0;
    virtual void processInput() = 0;
    virtual void closeWindow() = 0;
};

// 2. Concrete Implementations
class MacOSGUI : public GUIPlatform {
public:
    void createWindow(const std::string& title) override {
        std::cout << "macOS window created with title: " << title << std::endl;
    }
    void renderButton(const std::string& label) override {
        std::cout << "macOS button with label: " << label << " rendered" << std::endl;
    }
    void processInput() override {
        std::cout << "macOS GUI processing input" << std::endl;
    }
    void closeWindow() override {
        std::cout << "macOS window closed" << std::endl;
    }
};

class WindowsGUI : public GUIPlatform {
public:
    void createWindow(const std::string& title) override {
        std::cout << "Windows window created with title: " << title << std::endl;
    }
    void renderButton(const std::string& label) override {
        std::cout << "Windows button with label: " << label << " rendered" << std::endl;
    }
    void processInput() override {
        std::cout << "Windows GUI processing input" << std::endl;
    }
    void closeWindow() override {
        std::cout << "Windows window closed" << std::endl;
    }
};

// 3. Abstraction 
class App {
protected:
    GUIPlatform* platform;
public:
    explicit App(GUIPlatform* gui) : platform(gui) {}
    void run() {
        platform->createWindow("Multiplatform App");
        platform->renderButton("Click-Me");
        platform->processInput();
        platform->closeWindow();
    }
};

int main() {
    WindowsGUI windows;
    MacOSGUI macos;

    App windowsApp(&windows);
    App macosApp(&macos);

    std::cout << "Running Multiplatform App on Windows:\n";
    windowsApp.run();

    std::cout << "\nRunning Multiplatform App on macOS:\n";
    macosApp.run();

    return 0;
}

