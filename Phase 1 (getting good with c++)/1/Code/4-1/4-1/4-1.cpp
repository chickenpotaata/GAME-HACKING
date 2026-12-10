// 4-1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <chrono>
#include <ctime>
#include <string>
#include <thread>
struct TimerClass {
    TimerClass() {
        timestamp = std::time(0);
        this->name = nullptr;
    }
    TimerClass(const TimerClass& other) : timestamp{ other.timestamp } {
    }
    TimerClass(TimerClass&& other) noexcept : timestamp{ other.timestamp }, name{ other.name} {
        other.name = nullptr;
    }
    TimerClass(char* name) {
        this->timestamp = std::time(0);
        this->name = name;
    }
    ~TimerClass() {
        std::time_t time_delta = std::time(nullptr) - timestamp;
        if (name != nullptr) {
            printf("Age of timer: %\n", static_cast<long long>(time_delta));
        }
    }
    TimerClass operator=(TimerClass& other) noexcept {
        if (this == &other) return *this;

        timestamp = other.timestamp;
        name = other.name;

        other.name = nullptr;
        other.timestamp = 0;
        return *this;
    }
    TimerClass operator+(TimerClass& other) noexcept {
        timestamp += other.timestamp;
        return *this;
    }
    std::string toString() const {
        return std::to_string(timestamp);
    }

private:
    std::time_t timestamp;
    char* name;
};
int main()
{
    char name1[10] = "kekkonen";
    char name2[10] = "kekkonen";

    printf("Hello Time!\n");

    TimerClass time1 = TimerClass(name1);
    printf("Class time1: %s\n", time1.toString().c_str());

    std::this_thread::sleep_for(std::chrono::seconds(5));

    TimerClass time2 = TimerClass(name2);
    printf("Class time2: %s\n", time2.toString().c_str());

    std::this_thread::sleep_for(std::chrono::seconds(5));

    TimerClass time3 = time1 + time2;
    printf("class combined: %s\n", time3.toString().c_str());

    time3 = time2;
    printf("Time3 after being set to time2: %s\n", time3.toString().c_str());
    
}