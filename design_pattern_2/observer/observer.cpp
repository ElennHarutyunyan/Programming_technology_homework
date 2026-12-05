#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

template <typename T>
struct Observer {
    virtual ~Observer() = default;
    virtual void field_changed(T& source, const string& field_name) = 0;
};

template <typename T>
struct Observable {
    void notify(T& source, const string& name) {
        for (auto obs : observers) {
            obs->field_changed(source, name);
        }
    }

    void subscribe(Observer<T>* f) {
        observers.push_back(f);
    }

    void unsubscribe(Observer<T>* observer) {
        observers.erase(
            remove(observers.begin(), observers.end(), observer),
            observers.end()
        );
    }

private:
    vector<Observer<T>*> observers;
};

struct Person : Observable<Person> {
    explicit Person(int age) : age{age} {}

    int get_age() const { return age; }

    void set_age(const int age) {
        if (this->age == age) return;
        this->age = age;
        notify(*this, "age");
    }

private:
    int age;
};

struct ConsolePersonObserver : Observer<Person> {
    void field_changed(Person& source, const string& field_name) override {
        cout << "Person's " << field_name << " has changed to "
             << source.get_age() << ".\n";
    }
};

int main() {
    Person p{20};
    ConsolePersonObserver cpo;
    p.subscribe(&cpo);

    p.set_age(21);
    p.set_age(22);

    p.unsubscribe(&cpo);
    return 0;
}