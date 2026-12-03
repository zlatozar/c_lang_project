#include "data_structs/list.h"

#include <greatest.h>
#include "test_data.h"

TEST insert(void)
{
  List_T list = List_new();
  ASSERT(List_is_empty(list));

  List_insert(&list, Test_elm(1));
  List_insert(&list, Test_elm(2));
  List_insert(&list, Test_elm(3));

  ASSERT_EQ(3, List_length(list));

  List_destroy(&list, free_elm_fn);
  PASS();
}

TEST print(void)
{
  List_T list = List_new();

  List_insert(&list, Test_elm(3));
  List_insert(&list, Test_elm(2));
  List_insert(&list, Test_elm(1));

  List_print(list, print_fn);

  List_destroy(&list, free_elm_fn);
  PASS();
}

TEST delete_head(void)
{
  List_T list = List_new();

  List_insert(&list, Test_elm(3));
  List_insert(&list, Test_elm(2));
  List_insert(&list, Test_elm(1));

  /* Common pattern when work with pointer to pointer. */
  Data_T deleted;
  List_delete_head(&list, (Object_T*) &deleted);
  FREE(deleted);

  ASSERT_EQ(2, List_length(list));

  List_destroy(&list, free_elm_fn);
  PASS();
}

TEST append(void)
{
  List_T list = List_new();

  List_insert(&list, Test_elm(2));
  List_insert(&list, Test_elm(1));

  List_append(&list, Test_elm(42));
  ASSERT_EQ(3, List_length(list));

  List_destroy(&list, free_elm_fn);
  PASS();
}

TEST traverse(void)
{
  List_T list = List_new();

  List_insert(&list, Test_elm(30));
  List_insert(&list, Test_elm(20));
  List_insert(&list, Test_elm(10));
  ASSERT_EQ(3, List_length(list));

  ASSERT(List_traverse(list, apply_fn));

  List_destroy(&list, free_elm_fn);
  PASS();
}

TEST find_key(void)
{
  List_T list = List_new();

  List_append(&list, Test_elm(1));
  List_append(&list, Test_elm(2));
  List_append(&list, Test_elm(3));
  List_append(&list, Test_elm(42));

  Data_T key;
  NEW(key);
  key->value = 42;

  /* Contains found node. */
  node_t* match_node;

  ASSERT(List_find_key(list, equal_fn, (Object_T)key, &match_node));

  Data_T match_node_data = (Data_T)DATA(match_node);
  ASSERT(match_node_data->value == 42);

  List_destroy(&list, free_elm_fn);
  FREE(key);

  PASS();
}

TEST find_key_empty(void)
{
  List_T list = List_new();

  Data_T key;
  NEW(key);
  key->value = 42;

  node_t* match_node = nullptr;

  ASSERT_FALSE(List_find_key(list, equal_fn, (Object_T)key, &match_node));
  ASSERT_EQ(nullptr, match_node);

  FREE(key);

  PASS();
}

TEST length(void)
{
  List_T list = List_new();

  ASSERT_EQ(0, List_length(list));

  List_destroy(&list, free_elm_fn);
  PASS();
}

TEST free_non_empty(void)
{
  List_T list = List_new();

  /* `List_free` frees only the nodes, so the test keeps the data. */
  Object_T first = Test_elm(1);
  Object_T second = Test_elm(2);

  List_insert(&list, second);
  List_insert(&list, first);

  List_free(&list);
  ASSERT_EQ(0, List_length(list));

  FREE(first);
  FREE(second);
  PASS();
}

GREATEST_MAIN_DEFS();
int main(int argc, char** argv)
{
  GREATEST_MAIN_BEGIN();
  RUN_TEST(insert);
  RUN_TEST(print);
  RUN_TEST(delete_head);
  RUN_TEST(append);
  RUN_TEST(traverse);
  RUN_TEST(find_key);
  RUN_TEST(find_key_empty);
  RUN_TEST(length);
  RUN_TEST(free_non_empty);
  GREATEST_MAIN_END();
}
