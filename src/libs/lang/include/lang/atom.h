/**
 * @file    atom.h
 * @brief   Atom definition.
 *
 * Atoms could be used as keys in data structures. Two atoms are
 * identical if they point to the same location.
 */
#if !defined(LANG_ATOM_H)
#define LANG_ATOM_H

#include <stddef.h> /* size_t */

/**
 * @brief    Returns the atom for the `len` bytes at `str`.
 *
 * If an atom with the same bytes exists, it is returned. Otherwise a copy of the
 * bytes with a terminating `'\0'` is stored and returned. So equal byte sequences
 * give the same address, and atoms can be compared with `==`. The bytes may
 * include `'\0'`. Atoms are never freed; the caller must not modify or free one.
 *
 * @param[in]  str: Bytes of the atom. Must not be `nullptr`.
 * @param[in]  len: Number of bytes. Must be greater than `0`.
 * @return     The atom, a `'\0'`-terminated string.
 * @throw      `Precondition_Failed` if `str` is `nullptr` or `len` is `0`.
 * @throw      `Memory_Failed` if there is no memory for a new atom.
 */
[[nodiscard]] extern const char*  Atom_new   (const char* str, size_t len);

/**
 * @brief    Returns the atom for the `'\0'`-terminated string `str`.
 *
 * Same as `Atom_new(str, strlen(str))`, so the empty string is not accepted.
 *
 * @param[in]  str: String of the atom. Must not be `nullptr` or empty.
 * @return     The atom.
 * @throw      `Precondition_Failed` if `str` is `nullptr` or empty.
 * @throw      `Memory_Failed` if there is no memory for a new atom.
 */
[[nodiscard]] extern const char*  Atom_string(const char* str);

/**
 * @brief    Returns the length of atom `str`, not counting the terminating `'\0'`.
 *
 * `str` must be the address returned by `Atom_new` or `Atom_string`, not just a
 * string with the same text. The search goes through all atoms, so it is slow.
 *
 * @param[in]  str: An atom. Must not be `nullptr`.
 * @return     Length of the atom, or `0` if `str` is not an atom and `NDEBUG` is
 *             defined.
 * @throw      `Precondition_Failed` if `str` is `nullptr`.
 * @throw      `Assert_Failed` if `str` is not an atom.
 */
extern       size_t Atom_length(const char* str);

#endif  /* LANG_ATOM_H */
