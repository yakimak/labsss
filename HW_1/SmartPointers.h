#pragma once
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <cstddef>
#include <utility>
#include <vector>

// ============================================================================
// Вспомогательные классы для варианта 4: Арифметика указателей
// ============================================================================

class MemorySpanBase {
public:
    virtual ~MemorySpanBase() = default;
    virtual size_t size() const = 0;
};

// Вспомогательные умные указатели для MemorySpan
template<typename T>
class SmrtPtr {
private:
    T* m_ptr;
    size_t* m_refCount;

    void cleanup() {
        if (m_refCount) {
            (*m_refCount)--;
            if (*m_refCount == 0) {
                delete m_ptr;
                delete m_refCount;
            }
        }
    }

public:
    explicit SmrtPtr(T* ptr = nullptr) : m_ptr(ptr), m_refCount(ptr ? new size_t(1) : nullptr) {}

    SmrtPtr(const SmrtPtr<T>& other) : m_ptr(other.m_ptr), m_refCount(other.m_refCount) {
        if (m_refCount) (*m_refCount)++;
    }

    SmrtPtr(SmrtPtr<T>&& other) noexcept : m_ptr(other.m_ptr), m_refCount(other.m_refCount) {
        other.m_ptr = nullptr;
        other.m_refCount = nullptr;
    }

    ~SmrtPtr() { cleanup(); }

    SmrtPtr<T>& operator=(const SmrtPtr<T>& other) {
        if (this != &other) {
            cleanup();
            m_ptr = other.m_ptr;
            m_refCount = other.m_refCount;
            if (m_refCount) (*m_refCount)++;
        }
        return *this;
    }

    // Поддержка подтипизации
    template<typename U>
    SmrtPtr(const SmrtPtr<U>& other, typename std::enable_if<std::is_base_of<T, U>::value>::type* = nullptr)
        : m_ptr(other.get()), m_refCount(other.getRefCountPtr()) {
        if (m_refCount) (*m_refCount)++;
    }

    template<typename U>
    SmrtPtr<T>& operator=(const SmrtPtr<U>& other) {
        if (static_cast<const void*>(this) != static_cast<const void*>(&other)) {
            cleanup();
            m_ptr = other.get();
            m_refCount = other.getRefCountPtr();
            if (m_refCount) (*m_refCount)++;
        }
        return *this;
    }

    T* get() const { return m_ptr; }
    size_t use_count() const { return m_refCount ? *m_refCount : 0; }
    size_t* getRefCountPtr() const { return m_refCount; }
    explicit operator bool() const { return m_ptr != nullptr; }
};

template<typename T>
class UnqPtr {
private:
    T* ptr;

public:
    explicit UnqPtr(T* p = nullptr) : ptr(p) {}
    UnqPtr(const UnqPtr&) = delete;
    UnqPtr& operator=(const UnqPtr&) = delete;

    UnqPtr(UnqPtr&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    UnqPtr& operator=(UnqPtr&& other) noexcept {
        if (this != &other) {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    // Поддержка подтипизации
    template<typename U>
    UnqPtr(UnqPtr<U>&& other, typename std::enable_if<std::is_base_of<T, U>::value>::type* = nullptr)
        : ptr(other.release()) {}

    template<typename U>
    UnqPtr& operator=(UnqPtr<U>&& other) {
        if (static_cast<const void*>(this) != static_cast<const void*>(&other)) {
            delete ptr;
            ptr = other.release();
        }
        return *this;
    }

    ~UnqPtr() { delete ptr; }

    T* get() const { return ptr; }
    T* release() {
        T* temp = ptr;
        ptr = nullptr;
        return temp;
    }
    explicit operator bool() const { return ptr != nullptr; }
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
};

template<typename T>
class ShrdPtr {
private:
    T* ptr;
    size_t* referenceCount;

    void cleanup() {
        if (referenceCount) {
            --(*referenceCount);
            if (*referenceCount == 0) {
                delete ptr;
                delete referenceCount;
            }
            ptr = nullptr;
            referenceCount = nullptr;
        }
    }

public:
    explicit ShrdPtr(T* p = nullptr) : ptr(p), referenceCount(p ? new size_t(1) : nullptr) {}

    ShrdPtr(const ShrdPtr& other) : ptr(other.ptr), referenceCount(other.referenceCount) {
        if (referenceCount) ++(*referenceCount);
    }

    ShrdPtr& operator=(const ShrdPtr& other) {
        if (this != &other) {
            cleanup();
            ptr = other.ptr;
            referenceCount = other.referenceCount;
            if (referenceCount) ++(*referenceCount);
        }
        return *this;
    }

    // Поддержка подтипизации
    template<typename U>
    ShrdPtr(const ShrdPtr<U>& other, typename std::enable_if<std::is_base_of<T, U>::value>::type* = nullptr)
        : ptr(other.get()), referenceCount(other.getReferenceCount()) {
        if (referenceCount) ++(*referenceCount);
    }

    template<typename U>
    ShrdPtr<T>& operator=(const ShrdPtr<U>& other) {
        if (static_cast<const void*>(this) != static_cast<const void*>(&other)) {
            cleanup();
            ptr = other.get();
            referenceCount = other.getReferenceCount();
            if (referenceCount) ++(*referenceCount);
        }
        return *this;
    }

    ~ShrdPtr() { cleanup(); }

    T* get() const { return ptr; }
    size_t use_count() const { return referenceCount ? *referenceCount : 0; }
    size_t* getReferenceCount() const { return referenceCount; }
    explicit operator bool() const { return ptr != nullptr; }
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
};

// ============================================================================
// MemorySpan<T> - Коллекция типа «массив» (Вариант 4)
// ============================================================================

template<typename T>
class MemorySpan : public MemorySpanBase {
private:
    std::vector<T> data;  // Централизованное хранение объектов
    size_t size_;

public:
    explicit MemorySpan(size_t size = 0) : size_(size) {
        if (size > 0) {
            data.resize(size);
        }
    }

    MemorySpan(size_t size, const T& value) : size_(size) {
        data.resize(size, value);
    }

    // Запрет копирования (объекты хранятся централизованно)
    MemorySpan(const MemorySpan&) = delete;
    MemorySpan& operator=(const MemorySpan&) = delete;

    // Перемещение
    MemorySpan(MemorySpan&& other) noexcept : data(std::move(other.data)), size_(other.size_) {
        other.size_ = 0;
    }

    MemorySpan& operator=(MemorySpan&& other) noexcept {
        if (this != &other) {
            data = std::move(other.data);
            size_ = other.size_;
            other.size_ = 0;
        }
        return *this;
    }

    ~MemorySpan() = default;

    // Методы доступа через умные указатели
    ShrdPtr<T> Copy(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("MemorySpan: индекс вне границ");
        }
        return ShrdPtr<T>(new T(data[index]));  // Копирование объекта
    }

    UnqPtr<T> Get(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("MemorySpan: индекс вне границ");
        }
        return UnqPtr<T>(new T(data[index]));  // Копирование объекта
    }

    // Основной метод для варианта 4 - получение MsPtr с безопасной арифметикой
    // Объявление вложенного класса
    class MsPtr;

    MsPtr Locate(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("MemorySpan: индекс вне границ");
        }
        return MsPtr(this, index);
    }

    // Прямой доступ к элементам (для внутреннего использования)
    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("MemorySpan: индекс вне границ");
        }
        return data[index];
    }

    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("MemorySpan: индекс вне границ");
        }
        return data[index];
    }

    size_t size() const override { return size_; }
    bool empty() const { return size_ == 0; }

    // Итераторы для совместимости
    typename std::vector<T>::iterator begin() { return data.begin(); }
    typename std::vector<T>::iterator end() { return data.end(); }
    typename std::vector<T>::const_iterator begin() const { return data.begin(); }
    typename std::vector<T>::const_iterator end() const { return data.end(); }
};

// ============================================================================
// MsPtr - Умный указатель с безопасной арифметикой (Вариант 4)
// ============================================================================

template<typename T>
class MemorySpan<T>::MsPtr {
private:
    using AccessFn = T& (*)(void*, size_t);
    MemorySpanBase* baseContainer;   // Базовый контейнер (для проверок)
    void* rawContainer;              // Указатель на реальный контейнер
    MemorySpan<T>* typedContainer;   // Контейнер конкретного типа (может быть nullptr при подтипизации)
    size_t index;                    // Индекс в контейнере
    AccessFn accessFn;

    template<typename ContainerType, typename ActualType>
    static T& accessHelper(void* raw, size_t idx) {
        return static_cast<T&>((*static_cast<ContainerType*>(raw))[idx]);
    }

    // Проверка границ
    void checkBounds() const {
        if (!baseContainer) {
            throw std::runtime_error("MsPtr: контейнер не инициализирован");
        }
        if (index >= baseContainer->size()) {
            throw std::out_of_range("MsPtr: индекс вне границ контейнера");
        }
    }

public:
    // Конструкторы
    MsPtr()
        : baseContainer(nullptr), rawContainer(nullptr),
          typedContainer(nullptr), index(0), accessFn(nullptr) {}
    
    MsPtr(MemorySpan<T>* cont, size_t idx)
        : baseContainer(cont), rawContainer(cont),
          typedContainer(cont), index(idx),
          accessFn(&accessHelper<MemorySpan<T>, T>) {
        checkBounds();
    }

    // Копирование
    MsPtr(const MsPtr& other)
        : baseContainer(other.baseContainer),
          rawContainer(other.rawContainer),
          typedContainer(other.typedContainer),
          index(other.index),
          accessFn(other.accessFn) {}

    MsPtr& operator=(const MsPtr& other) {
        if (this != &other) {
            baseContainer = other.baseContainer;
            rawContainer = other.rawContainer;
            typedContainer = other.typedContainer;
            index = other.index;
            accessFn = other.accessFn;
        }
        return *this;
    }

    // Поддержка подтипизации: конструктор из MsPtr<U>, где U наследуется от T
    // Позволяет создавать MsPtr<Base> из MsPtr<Derived>
    // Примечание: используется reinterpret_cast, так как MemorySpan<U> и MemorySpan<T>
    // являются разными типами, но имеют одинаковую структуру памяти
    template<typename U,
             typename std::enable_if<std::is_base_of<T, U>::value && !std::is_same<T, U>::value, int>::type = 0>
    MsPtr(const typename MemorySpan<U>::MsPtr& other)
        : baseContainer(other.getBaseContainerPtr()),
          rawContainer(other.getRawContainerPtr()),
          typedContainer(nullptr),
          index(other.getIndex()),
          accessFn(&accessHelper<MemorySpan<U>, U>) {
        checkBounds();
    }

    // Поддержка подтипизации: оператор присваивания из MsPtr<U>
    template<typename U,
             typename std::enable_if<std::is_base_of<T, U>::value && !std::is_same<T, U>::value, int>::type = 0>
    MsPtr& operator=(const typename MemorySpan<U>::MsPtr& other) {
        if (static_cast<const void*>(this) != static_cast<const void*>(&other)) {
            baseContainer = other.getBaseContainerPtr();
            rawContainer = other.getRawContainerPtr();
            typedContainer = nullptr;
            index = other.getIndex();
            accessFn = &accessHelper<MemorySpan<U>, U>;
            checkBounds();
        }
        return *this;
    }

    // Перемещение
    MsPtr(MsPtr&& other) noexcept
        : baseContainer(other.baseContainer),
          rawContainer(other.rawContainer),
          typedContainer(other.typedContainer),
          index(other.index),
          accessFn(other.accessFn) {
        other.baseContainer = nullptr;
        other.rawContainer = nullptr;
        other.typedContainer = nullptr;
        other.index = 0;
        other.accessFn = nullptr;
    }

    MsPtr& operator=(MsPtr&& other) noexcept {
        if (this != &other) {
            baseContainer = other.baseContainer;
            rawContainer = other.rawContainer;
            typedContainer = other.typedContainer;
            index = other.index;
            accessFn = other.accessFn;
            other.baseContainer = nullptr;
            other.rawContainer = nullptr;
            other.typedContainer = nullptr;
            other.index = 0;
            other.accessFn = nullptr;
        }
        return *this;
    }

    ~MsPtr() = default;

    // Арифметика указателей (безопасная - никогда не выходит за границы)
    MsPtr operator+(ptrdiff_t offset) const {
        if (!baseContainer) {
            throw std::runtime_error("MsPtr: попытка арифметики с неинициализированным указателем");
        }
        ptrdiff_t newIndex = static_cast<ptrdiff_t>(index) + offset;
        if (newIndex < 0 || static_cast<size_t>(newIndex) >= baseContainer->size()) {
            throw std::out_of_range("MsPtr: арифметика указателя выходит за границы");
        }
        MsPtr tmp(*this);
        tmp.index = static_cast<size_t>(newIndex);
        return tmp;
    }

    MsPtr operator-(ptrdiff_t offset) const {
        return operator+(-offset);
    }

    MsPtr& operator++() {  // Префиксный ++
        if (!baseContainer) {
            throw std::runtime_error("MsPtr: попытка инкремента неинициализированного указателя");
        }
        if (index + 1 >= baseContainer->size()) {
            throw std::out_of_range("MsPtr: инкремент выходит за границы");
        }
        ++index;
        return *this;
    }

    MsPtr operator++(int) {  // Постфиксный ++
        MsPtr temp = *this;
        ++(*this);
        return temp;
    }

    MsPtr& operator--() {  // Префиксный --
        if (!baseContainer) {
            throw std::runtime_error("MsPtr: попытка декремента неинициализированного указателя");
        }
        if (index == 0) {
            throw std::out_of_range("MsPtr: декремент выходит за границы");
        }
        --index;
        return *this;
    }

    MsPtr operator--(int) {  // Постфиксный --
        MsPtr temp = *this;
        --(*this);
        return temp;
    }

    MsPtr& operator+=(ptrdiff_t offset) {
        *this = *this + offset;
        return *this;
    }

    MsPtr& operator-=(ptrdiff_t offset) {
        *this = *this - offset;
        return *this;
    }

    // Разность указателей
    ptrdiff_t operator-(const MsPtr& other) const {
        if (baseContainer != other.baseContainer) {
            throw std::runtime_error("MsPtr: разность указателей из разных контейнеров");
        }
        return static_cast<ptrdiff_t>(index) - static_cast<ptrdiff_t>(other.index);
    }

    // Операторы доступа
    T& operator*() const {
        checkBounds();
        if (!accessFn) {
            throw std::runtime_error("MsPtr: функция доступа не инициализирована");
        }
        return accessFn(rawContainer, index);
    }

    T* operator->() const {
        return &(**this);
    }

    // Оператор индексации
    T& operator[](ptrdiff_t offset) const {
        return *(*this + offset);
    }

    // Операторы сравнения
    bool operator==(const MsPtr& other) const {
        return baseContainer == other.baseContainer && index == other.index;
    }

    bool operator!=(const MsPtr& other) const {
        return !(*this == other);
    }

    bool operator<(const MsPtr& other) const {
        if (baseContainer != other.baseContainer) {
            throw std::runtime_error("MsPtr: сравнение указателей из разных контейнеров");
        }
        return index < other.index;
    }

    bool operator<=(const MsPtr& other) const {
        return *this < other || *this == other;
    }

    bool operator>(const MsPtr& other) const {
        return !(*this <= other);
    }

    bool operator>=(const MsPtr& other) const {
        return !(*this < other);
    }

    // Получение индекса
    size_t getIndex() const { return index; }
    
    // Проверка валидности
    explicit operator bool() const {
        return baseContainer != nullptr && index < baseContainer->size();
    }

    // Получение контейнера (для тестирования)
    MemorySpan<T>* getContainer() const { return typedContainer; }
    MemorySpanBase* getBaseContainerPtr() const { return baseContainer; }
    void* getRawContainerPtr() const { return rawContainer; }
};

// Вспомогательные функции создания
template<typename T, typename... Args>
SmrtPtr<T> make_smrt(Args&&... args) {
    return SmrtPtr<T>(new T(std::forward<Args>(args)...));
}
