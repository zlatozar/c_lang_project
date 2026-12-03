/**
 * @file    interface.h
 * @brief   Kind of interface.
 */
#if !defined(POLYMORPHIC_INTERFACE_H)
#define POLYMORPHIC_INTERFACE_H

/**
 * @brief    Table of operations that every implementation of the interface provides.
 *
 * Each implementation keeps its state in a private struct and hands it out as
 * `void*`, so client code depends only on this table. Client code calls the
 * operations through an `Interface_T`. See `impl_one` and `impl_two`.
 */
typedef struct interface_function_definitions {

  /**
   * @brief    Create a new object of this implementation.
   *
   * @return   The new object. Free it with `Interface_destroy` of the same table.
   */
  void* (*Interface_new)(void);

  /**
   * @brief    Add two numbers and the value stored in the object.
   *
   * @param[in]  interface_impl: Object returned by `Interface_new` of the same table.
   * @param[in]  a: First number.
   * @param[in]  b: Second number.
   * @return   The sum. The stored value depends on the implementation.
   */
  int (*Interface_add)(void* interface_impl, int a, int b);

  /**
   * @brief    Free an object returned by `Interface_new` of the same table.
   *
   * @param[in]  interface_impl: Object to free. Do not use it afterwards.
   */
  void (*Interface_destroy)(void* interface_impl);

} interface_t;

/**
 * @brief    Pointer to an operations table. Client code passes this type around.
 */
typedef interface_t* Interface_T;

#endif  /* POLYMORPHIC_INTERFACE_H */
