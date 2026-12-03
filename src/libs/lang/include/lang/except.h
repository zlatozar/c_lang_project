/**
 * @file    except.h
 * @brief   Exceptions definition.
 *
 * NOTE: TRY/CATCH clauses could be nested.
 * ATTENTION: Not thread safe.
 *
 * If the exception is not caught the behavior is as `assertion` failure - logs
 * where is thrown and aborts program. Use exceptions when you need and you can
 * recover after error.
 */
#if !defined(LANG_EXCEPT_H)
#define LANG_EXCEPT_H

#include <setjmp.h>  /* jmp_buf */

/**
 * @brief    Exception type.
 *
 * An exception is identified by the address of its object, not by its message.
 * Define each exception once as a global `const Except_T` and raise it with
 * `THROW`. To share it, declare it `extern` in a header.
 */
typedef struct Except_T {
  const char* message;  /*!< Printed if the exception is not caught. If it is
                             `nullptr`, the address of the object is printed. */
} Except_T;

/**
 * @brief    Short name for `struct Except_Frame`.
 *
 * Declared before the struct so that its `prev` field can use this name.
 */
typedef struct Except_Frame Except_Frame;

/**
 * @brief    Frame of one active TRY statement.
 *
 * `TRY` creates it as a local variable, sets `prev` and `env`, and pushes it on
 * `Except_stack`. `Except_throw` sets `file`, `line` and `exception` when an
 * exception is raised; before that they are not initialized.
 */
struct Except_Frame {
  Except_Frame* prev;         /*!< Enclosing frame, or `nullptr` for the outermost. */
  jmp_buf env;                /*!< Context saved by `setjmp` in `TRY`. */
  const char* file;           /*!< Source file where the exception was raised. */
  int line;                   /*!< Source line where the exception was raised. */
  const Except_T* exception;  /*!< Raised exception. */
};

/**
 * @brief    States of a TRY statement, kept in its local `Except_flag`.
 *
 * `Except_entered` must be `0`: it is what `setjmp` returns when `TRY` saves
 * the context. `Except_throw` jumps back with `Except_raised`.
 */
enum { Except_entered = 0,  /*!< The TRY body runs. */
       Except_raised,       /*!< An exception was raised and is not handled yet. */
       Except_handled,      /*!< A CATCH or ELSE clause handles the exception. */
       Except_finalized     /*!< No exception was raised and FINALLY runs. */
     };

/**
 * @brief    Global stack of active TRY frames.
 *
 * It points to the innermost frame, or is `nullptr` if no TRY is active. There
 * is one stack for the whole program, so exceptions are not thread safe.
 */
extern Except_Frame* Except_stack;

/**
 * @brief    Raised by `Assert` when its condition is zero.
 *
 * Global, like the other contract exceptions. If it is not caught, the program
 * aborts. The development allocator also raises it for a bad pointer passed to
 * `Memory_free` or `Memory_resize`.
 */
extern const Except_T Assert_Failed;

/**
 * @brief    Raised by `Require` when a pre-condition does not hold.
 *
 * Global. If it is not caught, the program aborts.
 */
extern const Except_T Precondition_Failed;

/**
 * @brief    Raised by `Ensure` when a post-condition does not hold.
 *
 * Global. If it is not caught, the program aborts.
 */
extern const Except_T Postcondition_Failed;

/**
 * @brief    Raised by `Invariant` when a data structure invariant does not hold.
 *
 * Global. If it is not caught, the program aborts.
 */
extern const Except_T Invariant_Failed;

/**
 * @brief    Raises exception `e` at source coordinate file and line.
 *
 * It is a run-time error if exception is `nullptr`.
 * Uncaught exceptions cause program termination.
 */
[[noreturn]] void Except_throw(const Except_T* e, const char* file, int line);

/**
 * @brief    Raises exception `e` at the current source file and line.
 *
 * Control passes to the innermost active TRY statement. If there is none, the
 * message and the source coordinates are printed to `stderr` and the program
 * aborts. It never returns.
 *
 * @param[in]  e: Exception to raise: an `Except_T` object, not a pointer.
 * @hideinitializer
 */
#define THROW(e) Except_throw(&(e), __FILE__, __LINE__)

/**
 * @brief    Raises the current exception again, with its original file and line.
 *
 * Use it in a CATCH or ELSE clause to pass the exception to the enclosing TRY,
 * for example after local clean-up. It reads the frame of the current TRY, and
 * only there does the frame hold a raised exception.
 *
 * @hideinitializer
 */
#define RETHROW Except_throw(Except_frame.exception,             \
                             Except_frame.file, Except_frame.line)

/**
 * @brief     A return statement used within TRY statements.
 *
 * It is a run-time error to use a C `return` statement in the TRY body: it
 * leaves a dead frame on the exception stack. `RETURN` pops the frame first.
 *
 * ATTENTION: Use `RETURN` only in the TRY body. The frame is popped before
 *            the expression in `RETURN exp` is evaluated, so `exp` must not
 *            raise: its exception would skip the handlers of this TRY. In
 *            CATCH, ELSE and FINALLY the frame is already popped, so use a
 *            plain `return` there.
 */
#define RETURN switch (Except_stack = Except_stack->prev, 0) default: return

/**
 * @brief    Starts a TRY statement.
 *
 * The full form is `TRY S CATCH(e1) S1 ... ELSE S0 FINALLY S2 END_TRY;`. The
 * CATCH, ELSE and FINALLY clauses are optional, but they must come in this
 * order. TRY statements can be nested.
 *
 * Leave the TRY body only by reaching its end or with `RETURN`: `return`,
 * `break` or `goto` leaves the frame on `Except_stack`. Only exceptions raised
 * in the TRY body are handled here; an exception raised in a clause goes to
 * the enclosing TRY.
 *
 * Local variables that are changed in the TRY body and read after an exception
 * must be `volatile`: after `longjmp` the values of other locals are not known.
 *
 * @hideinitializer
 */
#define TRY do {                            \
    volatile int Except_flag;               \
    Except_Frame Except_frame;              \
    Except_frame.prev = Except_stack;       \
    Except_stack = &Except_frame;           \
    Except_flag = setjmp(Except_frame.env); \
    if (Except_flag == Except_entered) {

/**
 * @brief    Handles exception `e` when the TRY body raises it.
 *
 * The exception then counts as handled and END_TRY does not raise it again;
 * use `RETHROW` in the clause to pass it on.
 *
 * @param[in]  e: Exception to handle: an `Except_T` object, matched by address.
 * @hideinitializer
 */
#define CATCH(e)                                                            \
      if (Except_flag == Except_entered) Except_stack = Except_stack->prev; \
    } else if (Except_frame.exception == &(e)) {                            \
      Except_flag = Except_handled;

/**
 * @brief    Handles any exception not handled by a previous CATCH.
 *
 * It runs only when an exception was raised; use FINALLY for code that must
 * always run. Use `RETHROW` in the clause to pass the exception on.
 *
 * @hideinitializer
 */
#define ELSE                                                                \
      if (Except_flag == Except_entered) Except_stack = Except_stack->prev; \
    } else {                                                                \
      Except_flag = Except_handled;

/**
 * @brief    Runs its code whether or not the TRY body raised an exception.
 *
 * It does not handle the exception: if no CATCH or ELSE clause handled it,
 * END_TRY raises it again after this clause. Put it after the CATCH and ELSE
 * clauses. It is skipped if a CATCH or ELSE clause of the same TRY raises.
 *
 * @hideinitializer
 */
#define FINALLY                                                             \
      if (Except_flag == Except_entered) Except_stack = Except_stack->prev; \
    } {                                                                     \
    if (Except_flag == Except_entered)                                      \
      Except_flag = Except_finalized;

/**
 * @brief    Ends a TRY statement.
 *
 * If no CATCH or ELSE clause handled the exception raised in the TRY body,
 * it raises it again in the enclosing TRY. Write it as `END_TRY;`.
 *
 * @hideinitializer
 */
#define END_TRY                                                             \
      if (Except_flag == Except_entered) Except_stack = Except_stack->prev; \
    } if (Except_flag == Except_raised) RETHROW;                            \
  } while (0)

#endif  /* LANG_EXCEPT_H */
