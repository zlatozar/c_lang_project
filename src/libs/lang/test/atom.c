#include "lang/atom.h"

#include <string.h>    /* strcmp */

#include <greatest.h>

/* __________________________________________________________________________ */

TEST same_string_gives_same_atom(void)
{
  const char* first  = Atom_string("queue");
  const char* second = Atom_string("queue");

  ASSERT_EQ(first, second);
  ASSERT_EQ(0, strcmp("queue", first));
  PASS();
}

TEST different_strings_give_different_atoms(void)
{
  ASSERT(Atom_string("list") != Atom_string("heap"));
  PASS();
}

TEST atom_knows_its_length(void)
{
  const char* atom = Atom_new("stack frame", 5);

  ASSERT_EQ(5, Atom_length(atom));
  ASSERT_EQ(0, strcmp("stack", atom));
  PASS();
}

GREATEST_MAIN_DEFS();
int main(int argc, char** argv)
{
  GREATEST_MAIN_BEGIN();
  RUN_TEST(same_string_gives_same_atom);
  RUN_TEST(different_strings_give_different_atoms);
  RUN_TEST(atom_knows_its_length);
  GREATEST_MAIN_END();
}
