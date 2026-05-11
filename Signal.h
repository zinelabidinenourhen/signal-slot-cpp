// Signal.h
#pragma once
#include <map>
#include <functional>
#include <mutex>

namespace evt {
    template <typename... Args>
    class Signal {
        private:
            std::map<int, std::function<void(Args...)>> slots;
            int id_slot = 0;
            std::recursive_mutex mtx;
        public:
            int connect(std::function<void(Args...)> slot) {
                std::lock_guard<std::recursive_mutex> lock(mtx);
                int id = id_slot++;
                slots[id] = slot;
                return id;
            }

            void emit(Args... args) {
                std::lock_guard<std::recursive_mutex> lock(mtx);
                auto slots_copy = slots;
                for (auto& [id, slot] : slots_copy)
                    slot(args...);
            }

            void disconnect(int id) {
                std::lock_guard<std::recursive_mutex> lock(mtx);
                slots.erase(id);
            }
    };
}