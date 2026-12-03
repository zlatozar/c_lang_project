#include "lang/assert.h"

/* Initialize GLOBAL. Could be thrown from anywhere. */
const Except_T Assert_Failed = { "Assertion failed" };
const Except_T Precondition_Failed = { "Pre-condition failed" };
const Except_T Postcondition_Failed = { "Post-condition failed" };
const Except_T Invariant_Failed = { "Invariant failed" };

/* NOTE: Parenthesis suppress macro expansion */

void (Assert)([[maybe_unused]] int exp)
{
  /* Invoke macro. */
  Assert(exp);
}

void (Require)([[maybe_unused]] int exp)
{
  Require(exp);
}

void (Ensure)([[maybe_unused]] int exp)
{
  Ensure(exp);
}

void (Invariant)([[maybe_unused]] int exp)
{
  Invariant(exp);
}
