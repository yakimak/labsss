#ifndef TURING_MACHINE_H
#define TURING_MACHINE_H

#include "Tape.h"
#include <string>
#include <map>
#include <set>
#include <vector>
#include <stdexcept>
#include <memory>

enum class MoveDirection {
    LEFT = -1,
    STAY = 0,
    RIGHT = 1
};

struct Transition {
    std::string current_state;
    char read_symbol;
    char write_symbol;
    std::string next_state;
    MoveDirection move;

    Transition(const std::string& cs, char rs, char ws, const std::string& ns, MoveDirection m)
        : current_state(cs), read_symbol(rs), write_symbol(ws), next_state(ns), move(m) {}
};

class TuringMachine {
private:
    Tape<char> tape_;
    int head_position_;
    std::string current_state_;
    std::string start_state_;
    std::set<std::string> accept_states_;
    std::set<std::string> reject_states_;
    std::map<std::pair<std::string, char>, Transition> transition_table_;
    size_t step_count_;
    size_t max_steps_;

    // Ключ для таблицы переходов: (состояние, символ)
    using TransitionKey = std::pair<std::string, char>;

public:
    TuringMachine(char blank_symbol = 'B', size_t max_steps = 1000000)
        : tape_(blank_symbol), head_position_(0), current_state_(""), 
          start_state_("q0"), step_count_(0), max_steps_(max_steps) {
        accept_states_.insert("accept");
        reject_states_.insert("reject");
    }

    // Инициализация ленты начальными данными
    void InitializeTape(const std::string& input, int start_pos = 0) {
        std::vector<char> data(input.begin(), input.end());
        tape_ = Tape<char>(tape_.GetBlankSymbol(), data, start_pos);
        head_position_ = start_pos;
        current_state_ = start_state_;
        step_count_ = 0;
    }

    // Добавить переход
    void AddTransition(const std::string& current_state, char read_symbol,
                      char write_symbol, const std::string& next_state, MoveDirection move) {
        TransitionKey key(current_state, read_symbol);
        transition_table_[key] = Transition(current_state, read_symbol, write_symbol, next_state, move);
    }

    // Установить начальное состояние
    void SetStartState(const std::string& state) {
        start_state_ = state;
        current_state_ = state;
    }

    // Добавить принимающее состояние
    void AddAcceptState(const std::string& state) {
        accept_states_.insert(state);
    }

    // Добавить отклоняющее состояние
    void AddRejectState(const std::string& state) {
        reject_states_.insert(state);
    }

    // Выполнить один шаг
    bool Step() {
        if (IsHalted()) {
            return false;
        }

        if (step_count_ >= max_steps_) {
            throw std::runtime_error("Machine exceeded maximum step count: " + std::to_string(max_steps_));
        }

        char current_symbol = tape_.Get(head_position_);
        TransitionKey key(current_state_, current_symbol);

        auto it = transition_table_.find(key);
        if (it == transition_table_.end()) {
            // Нет перехода - машина останавливается
            return false;
        }

        Transition& trans = it->second;

        // Записать символ
        tape_.Write(head_position_, trans.write_symbol);

        // Переместить головку
        head_position_ += static_cast<int>(trans.move);

        // Изменить состояние
        current_state_ = trans.next_state;

        step_count_++;

        return true;
    }

    // Выполнить до остановки
    void Run() {
        while (Step()) {
            // Продолжаем выполнение
        }
    }

    // Проверить, остановилась ли машина
    bool IsHalted() const {
        if (accept_states_.find(current_state_) != accept_states_.end()) {
            return true;
        }
        if (reject_states_.find(current_state_) != reject_states_.end()) {
            return true;
        }
        // Проверяем, есть ли переход для текущего состояния и символа
        char current_symbol = tape_.Get(head_position_);
        TransitionKey key(current_state_, current_symbol);
        return transition_table_.find(key) == transition_table_.end();
    }

    // Получить результат выполнения
    std::string GetResult() const {
        if (accept_states_.find(current_state_) != accept_states_.end()) {
            return "ACCEPT";
        }
        if (reject_states_.find(current_state_) != reject_states_.end()) {
            return "REJECT";
        }
        return "HALT";
    }

    // Геттеры
    int GetHeadPosition() const { return head_position_; }
    std::string GetCurrentState() const { return current_state_; }
    size_t GetStepCount() const { return step_count_; }
    Tape<char>& GetTape() { return tape_; }
    const Tape<char>& GetTape() const { return tape_; }
    std::string GetTapeContent(int from = -20, int to = 20) const {
        return tape_.ToString(from, to);
    }

};

#endif // TURING_MACHINE_H

