/**
 * @file    array.h
 * @brief   Contains array algorithms.
 */
#if !defined(ALGORITHMS_ARRAY_H)
#define ALGORITHMS_ARRAY_H

#ifdef __cplusplus
extern "C" {
#endif        /* __cplusplus */

/**
 * @brief    Find the smallest and the largest element of an array.
 *
 * Splits the array in halves recursively and combines the results of the halves, so it
 * needs about `3n/2` comparisons instead of `2n - 2` for two separate scans. The array
 * is not changed. Raises `Precondition_Failed` if `n` is not positive, unless
 * `NDEBUG` is defined.
 *
 * @param[in]  numlist: Array with at least `n` elements.
 * @param[in]  n: Number of elements to check. Must be greater than `0`.
 * @param[out] p_min_out: Receives the smallest element. Must not be `nullptr`.
 * @param[out] p_max_out: Receives the largest element. Must not be `nullptr`.
 */
void Array_minmax(int numlist[], int n, int* p_min_out, int* p_max_out);

#ifdef __cplusplus
}
#endif        /* __cplusplus */

#endif  /* ALGORITHMS_ARRAY_H */
