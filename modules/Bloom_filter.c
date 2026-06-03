#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "Bloom_filter.h"
#include "Hashfunc.h"

/*
 * Bloom filter backed by a true bit array.
 * `size` is the number of *bits* in the filter.
 * Bits are packed into an array of unsigned char (8 bits per byte).
 */
struct bloom_filter
{
    int size;             /* number of bits in the filter              */
    int capacity;         /* number of elements inserted so far        */
    unsigned char *array; /* bit array: ceil(size/8) bytes             */
};

/* ── private helpers ──────────────────────────────────────────────── */

static inline int num_bytes(int bits)
{
    return (bits + 7) / 8;   /* ceil(bits / 8) */
}

static inline void bit_set(unsigned char *array, int pos)
{
    array[pos / 8] |= (unsigned char)(1u << (pos % 8));
}

static inline int bit_get(const unsigned char *array, int pos)
{
    return (array[pos / 8] >> (pos % 8)) & 1u;
}

/* ── public API ───────────────────────────────────────────────────── */

BloomFilter bloomfilter_create(int size)
{
    if (size <= 0)
        return NULL;

    BloomFilter filter = malloc(sizeof(*filter));
    if (filter == NULL)
        return NULL;

    filter->size     = size;
    filter->capacity = 0;
    filter->array    = calloc((size_t)num_bytes(size), 1); /* calloc zeros memory */
    if (filter->array == NULL) {
        free(filter);
        return NULL;
    }

    return filter;
}

int bloomfilter_get_size(BloomFilter filter)
{
    if (filter == NULL)
        return -1;
    return filter->size;
}

int bloomfilter_get_cap(BloomFilter filter)
{
    if (filter == NULL)
        return -1;
    return filter->capacity;
}

/*
 * Estimated false-positive probability using the standard formula:
 *   p = (1 - e^(-k*n/m))^k
 * where k=K hash functions, n=capacity elements inserted, m=size bits.
 * Returns a value in [0.0, 1.0], or -1.0 on invalid input.
 */
double bloomfilter_false_positive_prob(BloomFilter filter)
{
    if (filter == NULL || filter->size <= 0)
        return -1.0;
    double exponent = -(double)K * filter->capacity / filter->size;
    return pow(1.0 - exp(exponent), (double)K);
}

void bloomfilter_insert(BloomFilter filter, const char *element)
{
    if (filter == NULL || element == NULL)
        return;

    for (int i = 0; i < K; i++) {
        int pos = (int)(hash_i(element, (unsigned int)i) % (unsigned long)filter->size);
        bit_set(filter->array, pos);
    }
    filter->capacity++;
}

/*
 * Returns 1 if element is *possibly* in the set, 0 if *definitely* not.
 * Early-exit: returns 0 at the first zero bit found.
 */
int bloomfilter_check_element(BloomFilter filter, const char *element)
{
    if (filter == NULL || element == NULL)
        return 0;

    for (int i = 0; i < K; i++) {
        int pos = (int)(hash_i(element, (unsigned int)i) % (unsigned long)filter->size);
        if (!bit_get(filter->array, pos))
            return 0;   /* definitely not present */
    }
    return 1;           /* possibly present */
}

void bloomfilter_destroy(BloomFilter filter)
{
    if (filter == NULL)
        return;
    free(filter->array);
    free(filter);
}
