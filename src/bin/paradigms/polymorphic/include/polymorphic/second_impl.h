/**
 * @file    second_impl.h
 * @brief   Second implementation of the interface from `interface.h`.
 *
 * Include `polymorphic/interface.h` before this header.
 */
#if !defined(POLYMORPHIC_INTERFACE_IMPL_TWO_H)
#define POLYMORPHIC_INTERFACE_IMPL_TWO_H

/**
 * @brief    Operations table of the second implementation.
 *
 * Its objects store `2`, so `Interface_add` returns `a + b + 2`. Every operation
 * also prints a line to `stdout`.
 */
extern interface_t impl_two;

#endif  /* POLYMORPHIC_INTERFACE_IMPL_TWO_H */
