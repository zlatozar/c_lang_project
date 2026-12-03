/**
 * @file    macros.h
 * @brief   Various macros definitions to easy day to day coding.
 */
#if !defined(LANG_MACROS_H)
#define LANG_MACROS_H

#include <stddef.h>  /* size_t, offsetof */

/**
 * @brief    Number of elements in the array `a`, as a `size_t` constant.
 *
 * `a` must be an array, not a pointer. An array function parameter is a pointer,
 * and with a pointer the result is wrong. If the size of `a` is not a multiple of
 * its element size, the expression divides by zero, so the compiler catches some
 * of these mistakes.
 *
 * @param[in]  a: Array object.
 * @hideinitializer
 */
#define ARRAY_SIZE(a)                                                  \
  ( (sizeof(a)/sizeof(0[a])) / ((size_t)(!(sizeof(a) % sizeof(0[a])))) )

/**
 * @brief    Pointer to the `type` object that contains the field `member` at `ptr`.
 *
 * `ptr` must point to the `member` field of a `type` object. `ptr` is not wrapped
 * in parentheses inside the macro, so pass a simple name, not an expression such
 * as `p + 1`.
 *
 * @param[in]  ptr: Pointer to the embedded field.
 * @param[in]  type: Type of the containing struct.
 * @param[in]  member: Name of the field inside `type`.
 * @return     Pointer of type `type *` to the containing object.
 * @hideinitializer
 */
#define CONTAINER_OF(ptr, type, member)              \
  ( (type *)(((char *)ptr) - offsetof(type, member)) )

/* __________________________________________________________________________ */
/*                                                                      Bits  */

/*
 * In the bit macros `v` is the target value and `bn` is a bit number: `0` is the
 * least significant bit. `bn` must be less than the width of `v` and the width of
 * `unsigned long`. The macros that change `v` need a modifiable lvalue.
 */

/**
 * @brief    `1` if `v` is not zero, `0` otherwise, as an `int`.
 *
 * @param[in]  v: Value to test.
 * @hideinitializer
 */
#define BOOL(v)            ( !(!(v)) )

/**
 * @brief    Value of bit `bn` of `v`, `0` or `1`. `v` is not changed.
 *
 * @param[in]  v: Value to read.
 * @param[in]  bn: Bit number.
 * @hideinitializer
 */
#define BIT_GET(v, bn)     ( ((v) >> (bn)) & 1UL   )

/**
 * @brief    Sets bit `bn` of `v` to `1`.
 *
 * @param[in,out] v: Variable to change.
 * @param[in]  bn: Bit number.
 * @hideinitializer
 */
#define BIT_SET(v, bn)     ( (v) |= (1UL << (bn))  )

/**
 * @brief    Sets bit `bn` of `v` to `0`.
 *
 * @param[in,out] v: Variable to change.
 * @param[in]  bn: Bit number.
 * @hideinitializer
 */
#define BIT_CLEAR(v, bn)   ( (v) &= ~(1UL << (bn)) )

/**
 * @brief    Value of `v` with bit `bn` inverted. `v` itself is not changed.
 *
 * Use `BIT_FLIP` to invert the bit in place.
 *
 * @param[in]  v: Value to read.
 * @param[in]  bn: Bit number.
 * @hideinitializer
 */
#define BIT_TOGGLE(v, bn)  ( (v) ^ (1UL << (bn))   )

/**
 * @brief    Inverts bit `bn` of `v`.
 *
 * @param[in,out] v: Variable to change.
 * @param[in]  bn: Bit number.
 * @hideinitializer
 */
#define BIT_FLIP(v, bn)    ( (v) ^= (1UL << (bn))  )

/**
 * @brief    `1` if bit `bn` of `v` is set, `0` otherwise, as an `int`.
 *
 * @param[in]  v: Value to test.
 * @param[in]  bn: Bit number.
 * @hideinitializer
 */
#define BIT_CHECK(v, bn)   ( !(!((v) & (1UL << (bn)))) )

/**
 * @brief    Mask that keeps only the lowest set bit of `v`; `0` if `v` is `0`.
 *
 * The result is the bit itself, not its number. `v` is evaluated three times, so
 * it must have no side effects.
 *
 * @param[in]  v: Value to read.
 * @hideinitializer
 */
#define LSB(v)             ( (v) ^ ((v) - 1UL) & (v) )

/**
 * @brief    Sets to `1` the bits of `v` that are set in the mask `m`.
 *
 * @param[in,out] v: Variable to change.
 * @param[in]  m: Mask.
 * @hideinitializer
 */
#define BITMASK_SET(v, m)        ( (v) |= (m)    )

/**
 * @brief    Sets to `0` the bits of `v` that are set in the mask `m`.
 *
 * @param[in,out] v: Variable to change.
 * @param[in]  m: Mask.
 * @hideinitializer
 */
#define BITMASK_CLEAR(v, m)      ( (v) &= (~(m)) )

/**
 * @brief    Inverts the bits of `v` that are set in the mask `m`.
 *
 * @param[in,out] v: Variable to change.
 * @param[in]  m: Mask.
 * @hideinitializer
 */
#define BITMASK_FLIP(v, m)       ( (v) ^= (m)    )

/**
 * @brief    `1` if all bits of the mask `m` are set in `v`, `0` otherwise.
 *
 * @param[in]  v: Value to test.
 * @param[in]  m: Mask.
 * @hideinitializer
 */
#define BITMASK_CHECK_ALL(v, m)  ( !(~(v) & (m)) )

/**
 * @brief    `1` if all bits of the mask `m` are set in `v`, `0` otherwise.
 *
 * @note     Despite its name, it checks all bits of `m`, the same as
 *           `BITMASK_CHECK_ALL`. To test for any bit, use `((v) & (m)) != 0`.
 *
 * @param[in]  v: Value to test.
 * @param[in]  m: Mask.
 * @hideinitializer
 */
#define BITMASK_CHECK_ANY(v, m)  ( ((v) & (m)) == (m) )

#endif  /* LANG_MACROS_H */
