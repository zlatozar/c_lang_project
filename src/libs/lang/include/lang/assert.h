/**
 * @file    assert.h
 * @brief   Contains tools to do contracts between function.
 */
#if !defined(LANG_ASSERT_H)
#define LANG_ASSERT_H

#include "lang/except.h"

#if defined(NDEBUG)

#define Assert(exp)    ((void)0)
#define Require(exp)   ((void)0)
#define Ensure(exp)    ((void)0)
#define Invariant(exp) ((void)0)

#else

/**
 * @brief    Ad hoc program logic check.
 *
 * Raises `Assert_Failed` if `exp` is zero. Syntactically, `Assert(exp)`
 * is an expression.
 *
 * @note If NDEBUG is defined when `assert.h` is included,
 *       assertions are disabled.
*/
extern void Assert(int exp);
/**
 * @brief    Pre-condition check.
 *
 * @see Assert
 */
extern void Require(int exp);
/**
 * @brief    Post-condition check.
 *
 * @see Assert
 */
extern void Ensure(int exp);
/**
 * @brief    Data structure integrity check.
 *
 * @see Assert
 */
extern void Invariant(int exp);

/**
 * @brief    Raises `Assert_Failed` if `exp` is zero.
 *
 * It is an expression of type `void`. With `NDEBUG` it expands to `((void)0)`
 * and does not evaluate `exp`, so `exp` must have no side effects.
 *
 * @param[in]  exp: Condition that must hold.
 * @hideinitializer
 */
#define Assert(exp)     ( (void)((exp) || (THROW(Assert_Failed), 0))        )

/**
 * @brief    Raises `Precondition_Failed` if `exp` is zero.
 *
 * Use it at function entry to check what the caller must guarantee. Like
 * `Assert`, it does not evaluate `exp` with `NDEBUG`.
 *
 * @param[in]  exp: Condition the caller must guarantee.
 * @hideinitializer
 */
#define Require(exp)    ( (void)((exp) || (THROW(Precondition_Failed), 0))  )

/**
 * @brief    Raises `Postcondition_Failed` if `exp` is zero.
 *
 * Use it before a function returns to check what the function promises. Like
 * `Assert`, it does not evaluate `exp` with `NDEBUG`.
 *
 * @param[in]  exp: Condition the function must guarantee on return.
 * @hideinitializer
 */
#define Ensure(exp)     ( (void)((exp) || (THROW(Postcondition_Failed), 0)) )

/**
 * @brief    Raises `Invariant_Failed` if `exp` is zero.
 *
 * Use it to check that a data structure is consistent. Like `Assert`, it does
 * not evaluate `exp` with `NDEBUG`.
 *
 * @param[in]  exp: Condition that holds for every valid data structure.
 * @hideinitializer
 */
#define Invariant(exp)  ( (void)((exp) || (THROW(Invariant_Failed), 0))      )

#endif  /* NDEBUG */
#endif  /* LANG_ASSERT_H */
