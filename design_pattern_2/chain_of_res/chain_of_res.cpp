#include <iostream>
#include <string>

// 1. Handler 
class AuthenticationHandler {
public:
    virtual ~AuthenticationHandler() = default;
    virtual void setNextHandler(AuthenticationHandler* handler) = 0;
    virtual void handleRequest(const std::string& request) = 0;
};

// 2. ConcreteHandler 
class UsernamePasswordHandler : public AuthenticationHandler {
private:
    AuthenticationHandler* nextHandler = nullptr;

public:
    void setNextHandler(AuthenticationHandler* handler) override {
        nextHandler = handler;
    }

    void handleRequest(const std::string& request) override {
        if (request == "username_password") {
            std::cout << "Authenticated using username and password." << std::endl;
        } else if (nextHandler != nullptr) {
            nextHandler->handleRequest(request);
        } else {
            std::cout << "Invalid authentication method." << std::endl;
        }
    }
};

// 3. ConcreteHandler 
class OAuthHandler : public AuthenticationHandler {
private:
    AuthenticationHandler* nextHandler = nullptr;

public:
    void setNextHandler(AuthenticationHandler* handler) override {
        nextHandler = handler;
    }

    void handleRequest(const std::string& request) override {
        if (request == "oauth_token") {
            std::cout << "Authenticated using OAuth token." << std::endl;
        } else if (nextHandler != nullptr) {
            nextHandler->handleRequest(request);
        } else {
            std::cout << "Invalid authentication method." << std::endl;
        }
    }
};

// 4. Client: 
int main() {
    AuthenticationHandler* handler1 = new UsernamePasswordHandler();
    AuthenticationHandler* handler2 = new OAuthHandler();

    handler1->setNextHandler(handler2);

    handler1->handleRequest("oauth_token");
    handler1->handleRequest("username_password");
    handler1->handleRequest("biometric");

    delete handler1;
    delete handler2;
    return 0;
}