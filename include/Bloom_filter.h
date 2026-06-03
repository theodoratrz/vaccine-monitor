#ifndef BLOOM_FILTER_H
#define BLOOM_FILTER_H

/*
 * Number of hash functions used by the filter.
 * With K=16, an optimally-sized filter achieves a very low false-positive rate.
 */
#define K 16

typedef struct bloom_filter *BloomFilter;

/* Create a Bloom filter with `size` bits. Returns NULL on failure. */
BloomFilter bloomfilter_create(int size);

/* Returns the number of bits in the filter, or -1 if filter is NULL. */
int bloomfilter_get_size(BloomFilter filter);

/* Returns the number of elements inserted so far, or -1 if filter is NULL. */
int bloomfilter_get_cap(BloomFilter filter);

/*
 * Estimated false-positive probability: (1 - e^(-k*n/m))^k.
 * Returns a value in [0.0, 1.0], or -1.0 on invalid input.
 */
double bloomfilter_false_positive_prob(BloomFilter filter);

/*
 * Insert `element` into the filter.
 * Does nothing if filter or element is NULL.
 */
void bloomfilter_insert(BloomFilter filter, const char *element);

/*
 * Returns 1 if `element` is *possibly* in the set.
 * Returns 0 if `element` is *definitely not* in the set.
 * Returns 0 if filter or element is NULL.
 */
int bloomfilter_check_element(BloomFilter filter, const char *element);

/* Free all memory associated with the filter. Safe to call with NULL. */
void bloomfilter_destroy(BloomFilter filter);

#endif /* BLOOM_FILTER_H */
