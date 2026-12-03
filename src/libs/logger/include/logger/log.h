/**
 * @file     log.h
 * @brief    Logs with different levels
 */
#if !defined(LOGGER_LOG_H)
#define LOGGER_LOG_H

#include <stdio.h>     /* fprintf, stdout */
#include <string.h>    /* strrchr         */

/**
 * @brief    Lowest level. With `LOG_LEVEL` set to it, nothing is printed.
 * @hideinitializer
 */
#define NO_LOG         0x00
/**
 * @brief    Level of `Log_error` and `Log_error_if` messages.
 * @hideinitializer
 */
#define ERROR_LEVEL    0x01
/**
 * @brief    Level of `Log_warn` messages.
 * @hideinitializer
 */
#define WARN_LEVEL     0x02
/**
 * @brief    Level of `Log_info` messages.
 * @hideinitializer
 */
#define INFO_LEVEL     0x03
/**
 * @brief    Level of `Log_debug` messages, the most detailed level.
 * @hideinitializer
 */
#define DEBUG_LEVEL    0x04

#if !defined(DEBUG)
/**
 * @brief    Use ANSI color codes in log output: `1` yes, `0` no.
 *
 * It is `0` when `DEBUG` is not defined and `1` when it is.
 * @hideinitializer
 */
#  define LOG_COLOR    0
/**
 * @brief    Most detailed level that is printed.
 *
 * A message is printed when its level is at most `LOG_LEVEL`. It is `ERROR_LEVEL`
 * when `DEBUG` is not defined and `DEBUG_LEVEL` when it is. The CMake Debug
 * configuration defines `DEBUG`, so it prints all levels. Do not pass `-DLOG_LEVEL`:
 * this header always defines it, and the redefinition fails the `-Werror` build.
 * Calls above the level are skipped and their arguments are not evaluated, but they
 * must still compile.
 * @hideinitializer
 */
#  define LOG_LEVEL    ERROR_LEVEL
#else
#  define LOG_COLOR    1
#  define LOG_LEVEL    DEBUG_LEVEL
#endif  /* !DEBUG */

#if LOG_COLOR
#  define COLOR_BLACK  "\033[0;30m"
#  define COLOR_RED    "\033[0;31m"
#  define COLOR_BLUE   "\033[1;34m"
#  define COLOR_GREEN  "\033[0;32m"
#  define COLOR_RESET  "\033[0m"
#else
/**
 * @brief    ANSI code for black text. Empty when `LOG_COLOR` is `0`.
 * @hideinitializer
 */
#  define COLOR_BLACK
/**
 * @brief    ANSI code for red text. Empty when `LOG_COLOR` is `0`.
 * @hideinitializer
 */
#  define COLOR_RED
/**
 * @brief    ANSI code for bold blue text. Empty when `LOG_COLOR` is `0`.
 * @hideinitializer
 */
#  define COLOR_BLUE
/**
 * @brief    ANSI code for green text. Empty when `LOG_COLOR` is `0`.
 * @hideinitializer
 */
#  define COLOR_GREEN
/**
 * @brief    ANSI code that resets the text style. Empty when `LOG_COLOR` is `0`.
 * @hideinitializer
 */
#  define COLOR_RESET
#endif  /* LOG_COLOR */

/**
 * @brief    Return the current local time as `YYYY-MM-DD HH:MM:SS`.
 *
 * Declared here because the logging macros call it for the time field. The result
 * points to a static buffer that the next call overwrites, so do not free it and do
 * not call the function from more than one thread.
 *
 * @return   Pointer to a static string with the formatted time.
 */
char* Log_time_now(void);

/**
 * @brief    Name of the current source file without its directory part.
 *
 * `__FILE__` expands where the logging macro is used, so the log line shows the
 * caller's file. Only `/` is treated as a path separator.
 * @hideinitializer
 */
#define LOG_FILE_NAME    strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__

#ifdef LOG_COLOR
/**
 * @brief    `printf` format of the prefix that starts every log line.
 *
 * The fields are time, level tag, file name, function name and line number. The tag
 * field is 16 characters wide, which fits the longest tag with its color codes.
 * @hideinitializer
 */
#  define LOG_FMT     "%s | %-16s | %-15s | %s:%d | "
/**
 * @brief    Level tag of debug lines, black when `LOG_COLOR` is `1`.
 * @hideinitializer
 */
#  define DEBUG_TAG   COLOR_BLACK "DEBUG" COLOR_RESET
/**
 * @brief    Level tag of error lines, red when `LOG_COLOR` is `1`.
 * @hideinitializer
 */
#  define ERROR_TAG   COLOR_RED "ERROR" COLOR_RESET
/**
 * @brief    Level tag of warning lines, bold blue when `LOG_COLOR` is `1`.
 * @hideinitializer
 */
#  define WARN_TAG    COLOR_BLUE "WARN" COLOR_RESET
/**
 * @brief    Level tag of info lines, green when `LOG_COLOR` is `1`.
 * @hideinitializer
 */
#  define INFO_TAG    COLOR_GREEN "INFO" COLOR_RESET
#else
#  define LOG_FMT    "%s | %-5s | %-15s | %s:%d | "
#  define DEBUG_TAG   "DEBUG"
#  define ERROR_TAG   "ERROR"
#  define WARN_TAG    "WARN"
#  define INFO_TAG    "INFO"
#endif  /* LOG_COLOR */

/* __________________________________________________________________________ */
/*                                                                Categories  */

/**
 * @brief    Internal: print one debug line to `stdout`. Use `Log_debug` instead.
 *
 * The last variadic argument fills the `%s` after `msg`. `Log_debug` passes `"\n"`
 * there, so a message with no format arguments still expands to a valid call.
 *
 * @param[in]  msg: Format string literal. It is joined to `LOG_FMT` at compile time.
 * @param[in]  ...: Arguments for `msg`, then the line ending.
 * @hideinitializer
 */
#define Log__debug(msg, ...) do {                                   \
    if (LOG_LEVEL >= DEBUG_LEVEL)                                   \
      fprintf(stdout, LOG_FMT msg "%s",                             \
              Log_time_now(), DEBUG_TAG,                            \
              LOG_FILE_NAME, __func__, __LINE__, __VA_ARGS__); } while (0)

/**
 * @brief    Log a debug message to `stdout` and end the line.
 *
 * Printed when `LOG_LEVEL` is at least `DEBUG_LEVEL`, by default only in builds
 * with `DEBUG`. Example: `Log_debug("size = %d", size);`
 *
 * @param[in]  ...: Format string literal (not a variable), then its arguments.
 * @hideinitializer
 */
#define Log_debug(...) do {                      \
    if (LOG_LEVEL >= DEBUG_LEVEL)                \
      Log__debug(__VA_ARGS__, "\n"); } while (0)

/**
 * @brief    Internal: print one error line to `stderr`. Use `Log_error` or
 *           `Log_error_if` instead.
 *
 * Works like `Log__debug`.
 *
 * @param[in]  msg: Format string literal. It is joined to `LOG_FMT` at compile time.
 * @param[in]  ...: Arguments for `msg`, then the line ending.
 * @hideinitializer
 */
#define Log__error(msg, ...) do {                                   \
    if (LOG_LEVEL >= ERROR_LEVEL)                                   \
      fprintf(stderr, LOG_FMT msg "%s",                             \
              Log_time_now(), ERROR_TAG,                            \
              LOG_FILE_NAME, __func__, __LINE__, __VA_ARGS__); } while (0)

/**
 * @brief    Log an error message to `stderr` and end the line.
 *
 * Printed when `LOG_LEVEL` is at least `ERROR_LEVEL`, by default in every build.
 *
 * @param[in]  ...: Format string literal (not a variable), then its arguments.
 * @hideinitializer
 */
#define Log_error(...) do {                       \
    if (LOG_LEVEL >= ERROR_LEVEL)                 \
      Log__error(__VA_ARGS__, "\n"); } while (0)


/**
 * @brief    Log an error message to `stderr` only when `condition` is non-zero.
 *
 * Otherwise the same as `Log_error`.
 *
 * @param[in]  condition: Expression to test. It is evaluated once, even when the
 *                        level hides the message.
 * @param[in]  ...: Format string literal (not a variable), then its arguments.
 * @hideinitializer
 */
#define Log_error_if(condition, ...) do {          \
    if (condition)                                 \
      if (LOG_LEVEL >= ERROR_LEVEL)                \
        Log__error(__VA_ARGS__, "\n"); } while (0)


/**
 * @brief    Internal: print one warning line to `stdout`. Use `Log_warn` instead.
 *
 * Works like `Log__debug`.
 *
 * @param[in]  msg: Format string literal. It is joined to `LOG_FMT` at compile time.
 * @param[in]  ...: Arguments for `msg`, then the line ending.
 * @hideinitializer
 */
#define Log__warn(msg, ...) do {                                    \
    if (LOG_LEVEL >= WARN_LEVEL)                                    \
      fprintf(stdout, LOG_FMT msg "%s",                             \
              Log_time_now(), WARN_TAG,                             \
              LOG_FILE_NAME, __func__, __LINE__, __VA_ARGS__); } while (0)

/**
 * @brief    Log a warning message to `stdout` and end the line.
 *
 * Printed when `LOG_LEVEL` is at least `WARN_LEVEL`, by default only in builds
 * with `DEBUG`.
 *
 * @param[in]  ...: Format string literal (not a variable), then its arguments.
 * @hideinitializer
 */
#define Log_warn(...) do {                      \
    if (LOG_LEVEL >= WARN_LEVEL)                \
      Log__warn(__VA_ARGS__, "\n"); } while (0)

/**
 * @brief    Internal: print one info line to `stdout`. Use `Log_info` instead.
 *
 * Works like `Log__debug`.
 *
 * @param[in]  msg: Format string literal. It is joined to `LOG_FMT` at compile time.
 * @param[in]  ...: Arguments for `msg`, then the line ending.
 * @hideinitializer
 */
#define Log__info(msg, ...) do {                                    \
    if (LOG_LEVEL >= INFO_LEVEL)                                    \
      fprintf(stdout, LOG_FMT msg "%s",                             \
              Log_time_now(), INFO_TAG,                             \
              LOG_FILE_NAME, __func__, __LINE__, __VA_ARGS__); } while (0)

/**
 * @brief    Log an info message to `stdout` and end the line.
 *
 * Printed when `LOG_LEVEL` is at least `INFO_LEVEL`, by default only in builds
 * with `DEBUG`.
 *
 * @param[in]  ...: Format string literal (not a variable), then its arguments.
 * @hideinitializer
 */
#define Log_info(...) do {                      \
    if (LOG_LEVEL >= INFO_LEVEL)                \
      Log__info(__VA_ARGS__, "\n"); } while (0)

/* __________________________________________________________________________ */
/*                                                             Debug session  */

/**
 * @brief    Print a green `ENTER` trace line with file, line and function to `stderr`.
 *
 * Put it at the start of a function body while debugging. It compiles only when
 * `DEBUG` is defined, because the expansion uses `DEBUG` as a value. The expansion
 * already ends with `;`.
 * @hideinitializer
 */
#define LOG_ENTER do {                                      \
    if (DEBUG)                                              \
      fprintf(stderr,                                       \
              COLOR_GREEN                                   \
              ">>>>>>>>>> ENTER: [%s:%d] %s() >>>>>>>>>>\n" \
              COLOR_RESET,                                  \
              __FILE__, __LINE__, __func__);                \
  } while (0);

/**
 * @brief    Print a red `EXIT` trace line with file, line and function to `stderr`.
 *
 * Counterpart of `LOG_ENTER`: put it before the function returns. It compiles only when
 * `DEBUG` is defined, because the expansion uses `DEBUG` as a value. The expansion
 * already ends with `;`.
 * @hideinitializer
 */
#define LOG_EXIT do {                                       \
    if (DEBUG)                                              \
      fprintf(stderr,                                       \
              COLOR_RED                                     \
              "<<<<<<<<<< EXIT:  [%s:%d] %s() <<<<<<<<<<\n" \
              COLOR_RESET,                                  \
              __FILE__, __LINE__, __func__);                \
  } while (0);


#endif  /* LOGGER_LOG_H */
