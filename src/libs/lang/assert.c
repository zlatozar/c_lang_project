#include "lang/assert.h"

/* Initialize GLOBAL. Could be thrown from anywhere. */
const Except_T Assert_Failed = { "Assertion failed" };
const Except_T Precondition_Failed = { "Pre-condition failed" };
const Except_T Postcondition_Failed = { "Post-condition failed" };
const Except_T Invariant_Failed = { "Invariant failed" };

/* NOTE: Parenthesis suppress macro expansion */

void (Assert)(int exp)
{
  (void)exp;  /* unused when NDEBUG removes the check */
  /* Invoke macro. */
  Assert(exp);
}

void (Require)(int exp)
{
  (void)exp;  /* unused when NDEBUG removes the check */
  Require(exp);
}

void (Ensure)(int exp)
{
  (void)exp;  /* unused when NDEBUG removes the check */
  Ensure(exp);
}

void (Invariant)(int exp)
{
  (void)exp;  /* unused when NDEBUG removes the check */
  Invariant(exp);
}
