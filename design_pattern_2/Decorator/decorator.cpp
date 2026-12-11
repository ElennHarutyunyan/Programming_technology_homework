#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Component {
public:
    virtual void draw() = 0;
    virtual ~Component() = default;
};

class Circle : public Component {
public:
    void draw() override {
        std::cout << "Drawing a circle" << std::endl;
    }
};

class Decorator : public Component {
protected:
    std::unique_ptr<Component> m_component;

public:
    explicit Decorator(std::unique_ptr<Component> component)
        : m_component{std::move(component)} {}

    void draw() override {
        if (m_component) {
            m_component->draw();
        }
    }
};

class Colored : public Decorator {
private:
    std::string m_color;

public:
    Colored(std::unique_ptr<Component> component, const std::string& color)
        : Decorator{std::move(component)}, m_color{color} {}

    void draw() override {
        Decorator::draw();
        std::cout << "Adding color " << m_color << std::endl;
    }
};

class Bordered : public Decorator {
private:
    int m_width;

public:
    Bordered(std::unique_ptr<Component> component, int width)
        : Decorator{std::move(component)}, m_width{width} {}

    void draw() override {
        Decorator::draw();
        std::cout << "Adding border of width " << m_width << std::endl;
    }
};

int main() {
    std::unique_ptr<Component> shape = std::make_unique<Bordered>(
        std::make_unique<Colored>(std::make_unique<Circle>(), "red"),
        5
    );

    shape->draw();
    return 0;
}