#ifndef TEST_CLASSES_H
#define TEST_CLASSES_H

#include <string>
#include <iostream>
#include "EncodingUtils.h"

// Базовый класс для тестирования полиморфизма
class Animal {
protected:
    std::string name;
    int age;

public:
    static int instanceCount;

    Animal(const std::string& n = "Неизвестное", int a = 0) : name(n), age(a) {
        ++instanceCount;
    }

    virtual ~Animal() {
        --instanceCount;
    }

    virtual void speak() const {
        std::wcout << Utf8ToWide(name) << L" издает звук\n";
    }

    virtual std::string getType() const {
        return "Animal";
    }

    std::string getName() const { return name; }
    int getAge() const { return age; }
    static int getInstanceCount() { return instanceCount; }

    bool operator==(const Animal& other) const {
        return name == other.name && age == other.age;
    }

    bool operator!=(const Animal& other) const {
        return !(*this == other);
    }
};

int Animal::instanceCount = 0;

// Производный класс
class Dog : public Animal {
private:
    std::string breed;

public:
    Dog(const std::string& n = "Собака", int a = 0, const std::string& b = "Неизвестная")
        : Animal(n, a), breed(b) {
    }

    ~Dog() override = default;

    void speak() const override {
        std::wcout << Utf8ToWide(name) << L" лает: Гав! Гав! (" << Utf8ToWide(breed) << L")\n";
    }

    std::string getType() const override {
        return "Dog";
    }

    std::string getBreed() const { return breed; }
};

// Еще один производный класс
class Cat : public Animal {
private:
    std::string color;

public:
    Cat(const std::string& n = "Кот", int a = 0, const std::string& c = "Неизвестный")
        : Animal(n, a), color(c) {
    }

    ~Cat() override = default;

    void speak() const override {
        std::wcout << Utf8ToWide(name) << L" мяукает: Мяу! Мяу!\n";
    }

    std::string getType() const override {
        return "Cat";
    }

    std::string getColor() const { return color; }
};

// Простой класс для тестирования базовой функциональности
class TestData {
private:
    int id;
    std::string data;

public:
    static int instanceCount;

    TestData(int i = 0, const std::string& d = "") : id(i), data(d) {
        ++instanceCount;
    }

    TestData(const TestData& other) : id(other.id), data(other.data) {
        ++instanceCount;
    }

    ~TestData() {
        --instanceCount;
    }

    int getId() const { return id; }
    std::string getData() const { return data; }
    static int getInstanceCount() { return instanceCount; }

    bool operator==(const TestData& other) const {
        return id == other.id && data == other.data;
    }

    bool operator!=(const TestData& other) const {
        return !(*this == other);
    }
};

int TestData::instanceCount = 0;

#endif // TEST_CLASSES_H

