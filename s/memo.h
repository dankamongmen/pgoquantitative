#ifndef PSIMUL_MEMO
#define PSIMUL_MEMO

#include <murmurhash.h>

// if nomemo, the cache is disabled. everything will act like a cache miss.
void init_cache(bool nomemo);
// if verbose, statistics will be printed.
int stop_cache(bool verbose);

// returns 0 iff we were already present in the cache, in which case we can
// use the stored results and elide execution. returns -1 if we were entered
// into cache, in which case we must call update_cache() on all exit paths
// to record the results delta. returns 1 if we were neither present nor
// entered (this would be due to aliasing an open entry), in which case we
// don't use the cache.
int check_cache(const simulstate &s, results &r, uint32_t *h, int *dom);

// close the open entry, recording the delta between results.
void update_cache(results &r, uint32_t h, int dom);

#endif
