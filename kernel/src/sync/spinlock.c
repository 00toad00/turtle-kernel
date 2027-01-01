#include <sync/spinlock.h>

void spin_lock(spinlock *l) {
    while (__atomic_exchange_n(&l->locked, 1, __ATOMIC_ACQUIRE)) {
        do {
            asm volatile ("nop");
        } while (__atomic_load_n(&l->locked, __ATOMIC_RELAXED));
    }
}

void spin_unlock(spinlock *l) {
    __atomic_store_n(&l->locked, 0, __ATOMIC_RELEASE);
}
