# Tests of the whole program. Each library tests its own modules in its test/ directory.
add_test(NAME program.exits_cleanly COMMAND c-lang-project)
add_test(NAME program.says_bye COMMAND c-lang-project)
set_tests_properties(program.says_bye PROPERTIES PASS_REGULAR_EXPRESSION "Bye!")
set_tests_properties(program.exits_cleanly program.says_bye PROPERTIES LABELS program)
