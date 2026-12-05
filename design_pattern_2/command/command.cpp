#include <iostream>
#include <memory>
#include <string>

class Editor {
private:
    std::string text;

public:
    void setText(const std::string& newText) {
        text = newText;
    }

    const std::string& getText() const {
        return text;
    }

    void print() const {
        std::cout << "Editor text: \"" << text << "\"\n";
    }
};


class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
};


class AppendTextCommand : public Command {
private:
    Editor& editor;
    std::string textToAppend;

public:
    AppendTextCommand(Editor& ed, const std::string& text)
        : editor(ed), textToAppend(text) {}

    void execute() override {
        editor.setText(editor.getText() + textToAppend);
    }
};


class Button {
private:
    std::unique_ptr<Command> command;

public:
    void setCommand(std::unique_ptr<Command> cmd) {
        command = std::move(cmd);
    }

    void click() {
        if (command) {
            command->execute();
        }
    }
};

int main() {
    Editor editor;
    editor.setText("Hello");

    Button appendButton;
    appendButton.setCommand(std::make_unique<AppendTextCommand>(editor, ", World!"));

    appendButton.click();
    editor.print(); 

    return 0;
}