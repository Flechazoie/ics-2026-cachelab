/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

/* Return whether all count blocks can coexist at the given stride. */
static int fits(int count, uint32_t stride)
{
    cache_flush();
    for (int i = 0; i < count; i++)
        cache_load(i * stride);
    for (int i = 0; i < count; i++)
        if (!cache_load(i * stride))
            return 0;
    return 1;
}

void solve(void)
{
    int b = 0;
    int E = 1;
    int s = 1;
    int policy = POLICY_LRU;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (cache_load(1u << b))
        b++;

    /* Nine set-index bits is the largest geometry allowed by the API. */
    while (fits(E + 1, 1u << (b + 9)))
        E++;
    while (fits(E + 1, 1u << (b + s)))
        s++;

    uint32_t stride = 1u << (b + s);
    if (E > 1) {
        int saw_hit = 0, saw_miss = 0;
        /* The extra block evicts block 0 under FIFO but preserves it under LRU. */
        for (int trial = 0; trial < 640 && !(saw_hit && saw_miss); trial++) {
            cache_flush();
            for (int i = 0; i < E; i++)
                cache_load(i * stride);
            cache_load(0);
            cache_load(E * stride);
            if (cache_load(0))
                saw_hit = 1;
            else
                saw_miss = 1;
        }
        if (saw_hit && saw_miss)
            policy = POLICY_RANDOM;
        else if (saw_miss)
            policy = POLICY_FIFO;
    }

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);
    report(b, s, E, policy, write_allocate);
}
