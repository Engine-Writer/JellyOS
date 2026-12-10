#pragma once

#include <type_traits>
#include <utilities/concepts.h++>

namespace Jelly
{
enum class MemoryOrder
{
    Relaxed = __ATOMIC_RELAXED,
    Consume = __ATOMIC_CONSUME,
    Acquire = __ATOMIC_ACQUIRE,
    Release = __ATOMIC_RELEASE,
    AcquireRelease = __ATOMIC_ACQ_REL,
    SequentiallyConsistent = __ATOMIC_SEQ_CST,
};

template <typename T>
    requires std::is_trivially_copyable_v<T> && std::is_copy_constructible_v<T> && std::is_move_constructible_v<T> &&
             std::is_copy_assignable_v<T> && std::is_move_assignable_v<T> &&
             std::is_same_v<T, typename std::remove_cv<T>::type>
struct Atomic
{
    inline static constexpr bool is_always_lock_free = __atomic_always_lock_free(sizeof(T), nullptr);

private:
    T value;

public:
    bool is_lock_free() const
    {
        return __atomic_is_lock_free(sizeof(T), &value);
    }

    void store(T new_value, MemoryOrder order = MemoryOrder::SequentiallyConsistent)
    {
        __atomic_store_n(&value, new_value, static_cast<int>(order));
    }

    T load(MemoryOrder order = MemoryOrder::SequentiallyConsistent) const
    {
        __atomic_load(&value, static_cast<int>(order));
    }

    operator T() const
    {
        return load();
    }

    T exchange(T new_value, MemoryOrder order = MemoryOrder::SequentiallyConsistent) const
    {
        return __atomic_exchange_n(&value, new_value, order);
    }

    T operator=(T new_value)
    {
        store(new_value);
        return new_value;
    }

    Atomic &operator=(const Atomic &) = delete;

    Atomic(T value) : value(value)
    {
    }
    Atomic(const Atomic &) = delete;
};
} // namespace Jelly
