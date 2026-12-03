/**
 * @file    first_impl.h
 * @brief   First implementation of the interface from `interface.h`.
 *
 * Include `polymorphic/interface.h` before this header.
 */
#if !defined(POLYMORPHIC_INTERFACE_IMPL_ONE_H)
#define POLYMORPHIC_INTERFACE_IMPL_ONE_H

/**
 * @brief    Operations table of the first implementation.
 *
 * Its objects store `1`, so `Interface_add` returns `a + b + 1`. Every operation
 * also prints a line to `stdout`.
 */
extern interface_t impl_one;

#endif  /* POLYMORPHIC_INTERFACE_IMPL_ONE_H */
