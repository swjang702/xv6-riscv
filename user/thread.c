
#include "kernel/types.h"
#include "kernel/riscv.h"
#include "user/user.h"
#include "user/thread.h"

// System call implemented in Part 1
extern int clone(void *stack);

// Create a new thread
int
thread_create(void *(*start_routine)(void *), void *arg)
{
    void *stack = malloc(PGSIZE);

    if (stack == 0)
        return -1;

    // RISC-V stack grows downward
    void *stack_top = (char *)stack + PGSIZE;

    int pid = clone(stack_top);

    if (pid < 0) {
        free(stack);
        return -1;
    }

    if (pid == 0) {
        start_routine(arg);
        exit(0);
    }

    return 0;
}

// Initialize the spinlock
void
lock_init(struct lock_t *lock)
{
    lock->locked = 0;
}

// Acquire the spinlock
void
lock_acquire(struct lock_t *lock)
{
    while (__sync_lock_test_and_set(&lock->locked, 1) != 0)
        ;

    __sync_synchronize();
}

// Release the spinlock
void
lock_release(struct lock_t *lock)
{
    __sync_synchronize();

    __sync_lock_release(&lock->locked);
}
