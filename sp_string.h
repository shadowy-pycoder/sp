// MIT License
//
// Copyright (c) 2026 shadowy-pycoder
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#ifndef SP_STRING_H_
#define SP_STRING_H_

#ifndef SP_STRING_DEF
#define SP_STRING_DEF
#endif // SP_STRING_DEF

#include "sp_buffer.h"
#include "sp_utils.h"

typedef struct SP_String {
    sp_u8 *data;
    sp_u64 len;
} SP_String;

typedef struct SP_StringView {
    sp_u8 *data;
    sp_u64 len;
} SP_StringView;

typedef struct SP_StringList {
    SP_String *ptr;
    sp_u64     size;
    sp_u64     capacity;
} SP_StringList;

typedef struct SP_StringViewList {
    SP_StringView *ptr;
    sp_u64         size;
    sp_u64         capacity;
} SP_StringViewList;

/**
 * @brief Creates a new string by copying a NUL-terminated C string.
 *
 * Memory is allocated using SP_MALLOC allocator.
 *
 * @param ctx  Allocator specific data.
 * @param s    NUL-terminated source string.
 *
 * @return Newly created string owning a copy of the data, or an empty
 *         string on failure.
 */
SP_STRING_DEF SP_String sp_string_create(void *ctx, const char *s);

/**
 * @brief Creates a new string from a printf-style format.
 *
 * The formatted result is written into memory allocated using sp
 * allocator. Format specifiers and argument rules are the same as for
 * printf. The result must be destroyed with sp_string_destroy using the
 * same allocator.
 *
 * @param ctx  Allocator specific data.
 * @param fmt  printf-style format string.
 * @param ...  Arguments matching the format specifiers.
 *
 * @return Newly created formatted string, or an empty string on failure
 */
SP_STRING_DEF SP_String sp_string_createf(void *ctx, const char *fmt, ...) SP_PRINTF_FORMAT(2, 3);

/**
 * @brief Destroys a string and releases its memory.
 *
 * Memory is released using  sp allocator. The string must have
 * been created with the same allocator. After the call the string is reset
 * and must not be used.
 *
 * @param ctx  Allocator specific data.
 * @param str  Pointer to the string to destroy.
 */
SP_STRING_DEF void sp_string_destroy(void *ctx, SP_String *str);

/**
 * @brief Checks whether a given string is empty.
 *
 * @param str  String to check.
 *
 * @return true if the string is empty, false otherwise.
 */
SP_STRING_DEF bool sp_string_is_empty(SP_String str);

/**
 * @brief Creates a new string by copying the contents of a string view.
 *
 * Memory is allocated using sp allocator. The view does not need
 * to be NUL-terminated, only its length is used.
 *
 * @param ctx Allocator specific data.
 * @param sv  Source string view.
 *
 * @return Newly created string owning a copy of the viewed data, or an empty
 *         string on failure.
 */
SP_STRING_DEF SP_String sp_string_from_string_view(void *ctx, SP_StringView sv);

/**
 * @brief Creates a deep copy of a string.
 *
 * Memory is allocated using sp allocator. The copy is independent
 * of the original and must be destroyed separately.
 *
 * @param ctx  Allocator specific data.
 * @param str  String to copy.
 *
 * @return Newly created copy of the string, or an empty string on failure.
 */
SP_STRING_DEF SP_String sp_string_copy(void *ctx, SP_String str);

/**
 * @brief Creates a lower case copy of a string.
 *
 * Only ASCII letters A-Z are converted, all other bytes are copied unchanged.
 * The original string is not modified. Memory is allocated using sp allocator.
 *
 * @param ctx  Allocator specific data.
 * @param str  Source string.
 *
 * @return Newly created lower case string, or an empty string on failure.
 */
SP_STRING_DEF SP_String sp_string_to_lower(void *ctx, SP_String str);

/**
 * @brief Creates an upper case copy of a string.
 *
 * Only ASCII letters a-z are converted, all other bytes are copied unchanged.
 * The original string is not modified. Memory is allocated using sp allocator.
 *
 * @param ctx  Allocator specific data.
 * @param str  Source string.
 *
 * @return Newly created upper case string, or an empty string on failure.
 */
SP_STRING_DEF SP_String sp_string_to_upper(void *ctx, SP_String str);

/**
 * @brief Creates a title case copy of a string.
 *
 * A letter is upper-cased if it is the first byte of the string or follows
 * an ASCII whitespace byte. All other ASCII letters are lower-cased and
 * non-letters are copied unchanged. The original string is not modified.
 * Memory is allocated using sp allocator.
 *
 * @param ctx  Allocator specific data.
 * @param str  Source string.
 *
 * @return Newly created title case string, or an empty string on failure.
 */
SP_STRING_DEF SP_String sp_string_to_title(void *ctx, SP_String str);

/**
 * @brief Joins a dynamic array of strings into a new string.
 *
 * @param ctx   Allocator specific data.
 * @param strs  Strings to join.
 * @param sep   Separator placed between elements.
 *
 * @return Newly created string owning a copy of the data, or an empty
 *         string on failure.
 */
SP_STRING_DEF SP_String sp_string_join(void *ctx, SP_StringList strs, SP_StringView sep);

/**
 * @brief Joins a dynamic array of string views into a new string.
 *
 * @param ctx  Allocator specific data.
 * @param svs  String views to join.
 * @param sep  Separator placed between elements.
 *
 * @return Newly created string owning a copy of the data, or an empty
 *         string on failure.
 */
SP_STRING_DEF SP_String sp_string_view_join(void *ctx, SP_StringViewList svs, SP_StringView sep);

/**
 * @brief Creates a string from buffer.
 *
 * @param ctx  Allocator specific data.
 * @param buf  Source buffer.
 *
 * @return Newly created string owning a copy of the data, or an empty
 *         string on failure.
 */
SP_STRING_DEF SP_String sp_string_from_buffer(void *ctx, SP_Buffer buf);

SP_STRING_DEF sp_u64 sp__cstring_len(const char *s);

SP_STRING_DEF bool sp_is_space(sp_u8 c);

#define SP_SView(s) \
    (SP_StringView) { .data = (s).data, .len = (s).len }

#define SP_SViewC(s) \
    (SP_StringView) { .data = (sp_u8 *)(s), .len = sp__cstring_len((s)) }

#define SP_SViewLit(s) \
    (SP_StringView) { .data = (sp_u8 *)(s), .len = sizeof((s)) - 1 }

#define SP_SViewBuf(b) \
    (SP_StringView) { .data = (sp_u8 *)(b).ptr, .len = (b).size }

#ifndef SP_STR_FMT
#define SP_STR_FMT "%.*s"
#endif // SP_STR_FMT
#ifndef SP_STR_ARG
#define SP_STR_ARG(sv) (int)(sv).len, (sv).data
#endif // SP_STR_ARG

/**
 * @brief Creates a string view over the data of a string.
 *
 * No memory is allocated and no data is copied. The view is valid only
 * as long as the source string is alive and unmodified.
 *
 * @param str  Source string.
 *
 * @return View referencing the string's data and length.
 */
SP_STRING_DEF SP_StringView sp_string_view_from_string(SP_String str);

/**
 * @brief Creates a string view over a NUL-terminated C string.
 *
 * No memory is allocated and no data is copied. The length is computed
 * with strlen, the terminating NUL is not included. The view is valid only
 * as long as the source buffer is alive and unmodified.
 *
 * @param s  NUL-terminated source string.
 *
 * @return View referencing the C string's data and length.
 */
SP_STRING_DEF SP_StringView sp_string_view_from_cstring(const char *s);

/**
 * @brief Creates a string view from buffer.
 *
 * No memory is allocated and no data is copied. The view is valid only
 * as long as the buffer is alive and unmodified.
 *
 * @param buf  Source buffer.
 *
 * @return View referencing the buffer's data and size.
 */
SP_STRING_DEF SP_StringView sp_string_view_from_buffer(SP_Buffer buf);

/**
 * @brief Compares two string views for exact equality.
 *
 * The comparison is case sensitive and byte-wise. Views are equal if they
 * have the same length and the same bytes.
 *
 * @param sv1  First view.
 * @param sv2  Second view.
 *
 * @return true if the views are equal, false otherwise.
 */
SP_STRING_DEF bool sp_string_view_compare(SP_StringView sv1, SP_StringView sv2);

/**
 * @brief Compares two string views for equality ignoring ASCII case.
 *
 * Only ASCII letters are case folded, all other bytes must match exactly.
 *
 * @param sv1  First view.
 * @param sv2  Second view.
 *
 * @return true if the views are equal ignoring ASCII case, false otherwise.
 */
SP_STRING_DEF bool sp_string_view_compare_icase(SP_StringView sv1, SP_StringView sv2);

/**
 * @brief Checks whether a view ends with the given suffix.
 *
 * The comparison is case sensitive. An empty suffix always matches.
 *
 * @param sv      View to check.
 * @param suffix  Suffix to look for.
 *
 * @return true if sv ends with suffix, false otherwise.
 */
SP_STRING_DEF bool sp_string_view_has_suffix(SP_StringView sv, SP_StringView suffix);

/**
 * @brief Checks whether a view starts with the given prefix.
 *
 * The comparison is case sensitive. An empty prefix always matches.
 *
 * @param sv      View to check.
 * @param prefix  Prefix to look for.
 *
 * @return true if sv starts with prefix, false otherwise.
 */
SP_STRING_DEF bool sp_string_view_has_prefix(SP_StringView sv, SP_StringView prefix);

/**
 * @brief Removes a single trailing suffix from a view.
 *
 * If sv does not end with suffix, it is returned unchanged. At most one
 * occurrence is removed. No data is copied.
 *
 * @param sv      Source view.
 * @param suffix  Suffix to remove.
 *
 * @return View without the suffix, or sv if the suffix did not match.
 */
SP_STRING_DEF SP_StringView sp_string_view_trim_suffix(SP_StringView sv, SP_StringView suffix);

/**
 * @brief Removes a single leading prefix from a view.
 *
 * If sv does not start with prefix, it is returned unchanged. At most one
 * occurrence is removed. No data is copied.
 *
 * @param sv      Source view.
 * @param prefix  Prefix to remove.
 *
 * @return View without the prefix, or sv if the prefix did not match.
 */
SP_STRING_DEF SP_StringView sp_string_view_trim_prefix(SP_StringView sv, SP_StringView prefix);

/**
 * @brief Finds the first occurrence of a substring in a view.
 *
 * An empty substring matches at index 0.
 *
 * @param sv      View to search in.
 * @param substr  Substring to look for.
 *
 * @return Byte offset of the first match, or -1 if not found.
 */
SP_STRING_DEF sp_i64 sp_string_view_index(SP_StringView sv, SP_StringView substr);

/**
 * @brief Finds the first occurrence of a substring in a view starting from byte offset.
 *
 * An empty substring matches at index equal to byte offset.
 *
 * @param sv      View to search in.
 * @param offset  Byte offset to start from.
 * @param substr  Substring to look for.
 *
 * @return Byte offset of the first match, or -1 if not found.
 */
SP_STRING_DEF sp_i64 sp_string_view_index_from_offset(SP_StringView sv, sp_u64 offset, SP_StringView substr);

/**
 * @brief Finds the last occurrence of a substring in a view.
 *
 * Overlapping matches are considered. An empty substring matches at the
 * length of sv.
 *
 * @param sv      View to search in.
 * @param substr  Substring to look for.
 *
 * @return Byte offset of the last match, or -1 if not found.
 */
SP_STRING_DEF sp_i64 sp_string_view_last_index(SP_StringView sv, SP_StringView substr);

/**
 * @brief Counts the number of non-overlapping substrings in a view.
 *
 * If substr is empty, the result is the length of sv in bytes plus 1.
 *
 * @param sv      View to search in.
 * @param substr  Substring to count to.
 *
 * @return Count of substrings.
 */
SP_STRING_DEF sp_i64 sp_string_view_count(SP_StringView sv, SP_StringView substr);

/**
 * @brief Checks whether a view contains a substring.
 *
 * Equivalent to sp_string_view_index(sv, substr) >= 0.
 *
 * @param sv      View to search in.
 * @param substr  Substring to look for.
 *
 * @return true if substr occurs in sv, false otherwise.
 */
SP_STRING_DEF bool sp_string_view_contains(SP_StringView sv, SP_StringView substr);

/**
 * @brief Finds the first occurrence of a byte in a view.
 *
 * @param sv  View to search in.
 * @param b   Byte to look for.
 *
 * @return Byte offset of the first match, or -1 if not found.
 */
SP_STRING_DEF sp_i64 sp_string_view_byte_index(SP_StringView sv, sp_u8 b);

/**
 * @brief Checks whether a view contains a byte.
 *
 * @param sv  View to search in.
 * @param b   Byte to look for.
 *
 * @return true if b occurs in sv, false otherwise.
 */
SP_STRING_DEF bool sp_string_view_contains_byte(SP_StringView sv, sp_u8 b);

/**
 * @brief Removes leading and trailing ASCII whitespace from a view.
 *
 * Whitespace is space, \\t, \\n, \\v, \\f and \\r. Other bytes, including
 * control characters and bytes >= 0x80, are kept. No data is copied.
 *
 * @param sv  Source view.
 *
 * @return View without leading and trailing whitespace.
 */
SP_STRING_DEF SP_StringView sp_string_view_trim_space(SP_StringView sv);

/**
 * @brief Removes leading bytes that are present in a cutset.
 *
 * The cutset is treated as a set of bytes, order and duplicates do not
 * matter. Matching is case sensitive. An empty cutset leaves the view
 * unchanged. No data is copied.
 *
 * @param sv      Source view.
 * @param cutset  Bytes to remove from the start.
 *
 * @return View without the leading cutset bytes.
 */
SP_STRING_DEF SP_StringView sp_string_view_trim_left(SP_StringView sv, SP_StringView cutset);

/**
 * @brief Removes trailing bytes that are present in a cutset.
 *
 * The cutset is treated as a set of bytes, order and duplicates do not
 * matter. Matching is case sensitive. An empty cutset leaves the view
 * unchanged. No data is copied.
 *
 * @param sv      Source view.
 * @param cutset  Bytes to remove from the end.
 *
 * @return View without the trailing cutset bytes.
 */
SP_STRING_DEF SP_StringView sp_string_view_trim_right(SP_StringView sv, SP_StringView cutset);

/**
 * @brief Removes leading and trailing bytes that are present in a cutset.
 *
 * Equivalent to trim_left followed by trim_right with the same cutset.
 * No data is copied.
 *
 * @param sv      Source view.
 * @param cutset  Bytes to remove from both ends.
 *
 * @return View without the leading and trailing cutset bytes.
 */
SP_STRING_DEF SP_StringView sp_string_view_trim(SP_StringView sv, SP_StringView cutset);

/**
 * @brief Checks whether a given string view is empty.
 *
 * @param str  String view to check.
 *
 * @return true if the string view is empty, false otherwise.
 */
SP_STRING_DEF bool sp_string_view_is_empty(SP_StringView sv);

/**
 * @brief Splits a string view into subviews separated by sep.
 *
 * @param ctx  Allocator specific data.
 * @param sv   String view to split.
 * @param sep  Separator, may be empty.
 *
 * @return List of subviews, or an empty list on failure.
 */
SP_STRING_DEF SP_StringViewList sp_string_view_split(void *ctx, SP_StringView sv, SP_StringView sep);

#endif // SP_STRING_H_

// #define SP_STRING_IMPLEMENTATION
#ifdef SP_STRING_IMPLEMENTATION
#ifndef SP_STRING_IMPLEMENTATION_GUARD_
#define SP_STRING_IMPLEMENTATION_GUARD_
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

SP_STRING_DEF SP_String sp_string_create(void *ctx, const char *s)
{
    SP_String str = { 0 };
    str.len = sp__cstring_len(s);
    if (str.len == 0) return (SP_String) { 0 };
    str.data = (sp_u8 *)SP_MALLOC(ctx, sizeof(*str.data) * str.len, SP_ALIGNOF(sp_u8));
    if (str.data == NULL) return (SP_String) { 0 };
    memcpy(str.data, s, str.len);
    return str;
}

SP_STRING_DEF SP_String sp_string_createf(void *ctx, const char *fmt, ...)
{
    SP_String str = { 0 };
    va_list   ap;
    va_start(ap, fmt);
    int len = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);
    if (len <= 0) return (SP_String) { 0 };
    str.data = (sp_u8 *)SP_MALLOC(ctx, sizeof(*str.data) * (size_t)(len + 1), SP_ALIGNOF(sp_u8));
    if (str.data == NULL) return (SP_String) { 0 };
    va_start(ap, fmt);
    int n = vsnprintf((char *)str.data, (size_t)(len + 1), fmt, ap);
    va_end(ap);
    if (n < 0) {
        sp_string_destroy(ctx, &str);
        return (SP_String) { 0 };
    }
    str.len = (sp_u64)len;
    return str;
}

SP_STRING_DEF void sp_string_destroy(void *ctx, SP_String *str)
{
    SP_FREE(ctx, str->data);
    str->data = NULL;
    str->len = 0;
}

SP_STRING_DEF bool sp_string_is_empty(SP_String str)
{
    return str.data == NULL || str.len == 0;
}

SP_STRING_DEF SP_String sp_string_from_string_view(void *ctx, SP_StringView sv)
{
    if (sv.len == 0) return (SP_String) { 0 };
    SP_String str = (SP_String) { 0 };
    str.len = sv.len;
    str.data = (sp_u8 *)SP_MALLOC(ctx, sizeof(*str.data) * str.len, SP_ALIGNOF(sp_u8));
    if (str.data == NULL) {
        return (SP_String) { 0 };
    }
    memcpy(str.data, sv.data, str.len);
    return str;
}

SP_STRING_DEF SP_String sp_string_copy(void *ctx, SP_String str)
{
    if (sp_string_is_empty(str)) return (SP_String) { 0 };
    SP_String out = (SP_String) { 0 };
    out.len = str.len;
    out.data = (sp_u8 *)SP_MALLOC(ctx, sizeof(*str.data) * str.len, SP_ALIGNOF(sp_u8));
    if (out.data == NULL) {
        return (SP_String) { 0 };
    }
    memcpy(out.data, str.data, out.len);
    return out;
}

SP_STRING_DEF SP_String sp_string_to_lower(void *ctx, SP_String str)
{
    if (sp_string_is_empty(str)) return (SP_String) { 0 };
    SP_String out = sp_string_copy(ctx, str);
    for (sp_u64 i = 0; i < out.len; i++) {
        if (out.data[i] >= 'A' && out.data[i] <= 'Z') {
            out.data[i] |= (sp_u8)(1 << 5);
        }
    }
    return out;
}

SP_STRING_DEF SP_String sp_string_to_upper(void *ctx, SP_String str)
{
    if (sp_string_is_empty(str)) return (SP_String) { 0 };
    SP_String out = sp_string_copy(ctx, str);
    for (sp_u64 i = 0; i < out.len; i++) {
        if (out.data[i] >= 'a' && out.data[i] <= 'z') {
            out.data[i] &= (sp_u8)(~(1 << 5));
        }
    }
    return out;
}

SP_STRING_DEF SP_String sp_string_to_title(void *ctx, SP_String str)
{
    if (sp_string_is_empty(str)) return (SP_String) { 0 };
    SP_String out = sp_string_copy(ctx, str);
    sp_u8    *left = out.data;
    sp_u8    *right = out.data + out.len;
    bool      title_applied = false;
    while (right - left > 0) {
        if (sp_is_space(*left)) {
            while (left < right && sp_is_space(*left)) left++;
            title_applied = false;
            continue;
        }
        if (!title_applied) {
            if (*left >= 'a' && *left <= 'z') {
                *left &= (sp_u8)(~(1 << 5));
            }
            title_applied = true;
        } else if (*left >= 'A' && *left <= 'Z') {
            *left |= 1 << 5;
        }
        left++;
    }
    return out;
}

SP_STRING_DEF SP_String sp_string_join(void *ctx, SP_StringList strs, SP_StringView sep)
{
    if (strs.size == 0) {
        return (SP_String) { 0 };
    }
    if (strs.size == 1) {
        return sp_string_copy(ctx, strs.ptr[0]);
    }
    sp_u64 n = 0;
    if (sep.len > 0) {
        if (sep.len >= UINT64_MAX / (strs.size - 1)) {
            return (SP_String) { 0 };
        }
        n += sep.len * (strs.size - 1);
    }

    sp_dyna_foreach(&strs, strp)
    {
        if (strp->len > UINT64_MAX - n) {
            return (SP_String) { 0 };
        }
        n += strp->len;
    }
    SP_Buffer *buf = sp_buffer_create(ctx, n);
    sp_buffer_append(buf, (const void *)strs.ptr[0].data, strs.ptr[0].len);

#ifdef SP_TYPEOF
    sp_dyna_foreach_from_offset(&strs, strp, 1)
#else
    sp_dyna_foreach_from_offset(&strs, SP_String, strp, 1)
#endif
    {
        sp_buffer_append(buf, (const void *)sep.data, sep.len);
        sp_buffer_append(buf, (const void *)strp->data, strp->len);
    }
    SP_String str = sp_string_from_buffer(ctx, *buf);
    sp_buffer_destroy(buf);
    return str;
}

SP_STRING_DEF SP_String sp_string_view_join(void *ctx, SP_StringViewList svs, SP_StringView sep)
{
    if (svs.size == 0) {
        return (SP_String) { 0 };
    }
    if (svs.size == 1) {
        return sp_string_from_string_view(ctx, svs.ptr[0]);
    }
    sp_u64 n = 0;
    if (sep.len > 0) {
        if (sep.len >= UINT64_MAX / (svs.size - 1)) {
            return (SP_String) { 0 };
        }
        n += sep.len * (svs.size - 1);
    }

    sp_dyna_foreach(&svs, svp)
    {
        if (svp->len > UINT64_MAX - n) {
            return (SP_String) { 0 };
        }
        n += svp->len;
    }
    SP_Buffer *buf = sp_buffer_create(ctx, n);
    sp_buffer_grow(buf, n);
    sp_buffer_append(buf, (const void *)svs.ptr[0].data, svs.ptr[0].len);
#ifdef SP_TYPEOF
    sp_dyna_foreach_from_offset(&svs, svp, 1)
#else
    sp_dyna_foreach_from_offset(&svs, SP_StringView, svp, 1)
#endif
    {
        sp_buffer_append(buf, (const void *)sep.data, sep.len);
        sp_buffer_append(buf, (const void *)svp->data, svp->len);
    }
    SP_String str = sp_string_from_buffer(ctx, *buf);
    sp_buffer_destroy(buf);
    return str;
}

SP_STRING_DEF SP_String sp_string_from_buffer(void *ctx, SP_Buffer buf)
{
    if (buf.size == 0) return (SP_String) { 0 };
    SP_String str = (SP_String) { 0 };
    str.len = buf.size;
    if (str.len == 0) {
        return (SP_String) { 0 };
    }
    str.data = (sp_u8 *)SP_MALLOC(ctx, sizeof(*str.data) * str.len, SP_ALIGNOF(sp_u8));
    if (str.data == NULL) {
        return (SP_String) { 0 };
    }
    memcpy(str.data, buf.ptr, str.len);
    return str;
}

SP_STRING_DEF sp_u64 sp__cstring_len(const char *s)
{
    const sp_u8 *p = (const sp_u8 *)s;
    while (*p++);
    return (sp_u64)(p - (const sp_u8 *)s - 1);
}

SP_STRING_DEF bool sp_is_space(sp_u8 c)
{
    return (c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == '\f' || c == '\v');
}

SP_STRING_DEF SP_StringView sp_string_view_from_string(SP_String str)
{
    return (SP_StringView) { .data = str.data, .len = str.len };
}

SP_STRING_DEF SP_StringView sp_string_view_from_cstring(const char *s)
{
    return (SP_StringView) { .data = (sp_u8 *)s, .len = sp__cstring_len(s) };
}

SP_STRING_DEF SP_StringView sp_string_view_from_buffer(SP_Buffer buf)
{
    return (SP_StringView) { .data = buf.ptr, .len = buf.size };
}

SP_STRING_DEF bool sp_string_view_compare(SP_StringView sv1, SP_StringView sv2)
{
    if (sv1.len != sv2.len) return false;
    if (sv1.len == 0) return true;
    return memcmp(sv1.data, sv2.data, sv1.len) == 0;
}

SP_STRING_DEF bool sp_string_view_compare_icase(SP_StringView sv1, SP_StringView sv2)
{
    if (sv1.len != sv2.len) return false;
    for (sp_u64 i = 0; i < sv1.len; i++) {
        sp_u8 c1 = sv1.data[i];
        sp_u8 c2 = sv2.data[i];
        if ((c1 >= 'A' && c1 <= 'Z') || (c1 >= 'a' && c1 <= 'z')) {
            c1 |= (1 << 5);
            c2 |= (1 << 5);
        }
        if (c1 != c2) return false;
    }
    return true;
}

SP_STRING_DEF bool sp_string_view_has_suffix(SP_StringView sv, SP_StringView suffix)
{

    if (suffix.len == 0) return true; // technically this is not needed see https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf 6.5.6p8
    if (sv.len < suffix.len) return false;
    return memcmp(&sv.data[sv.len - suffix.len], suffix.data, suffix.len) == 0;
}

SP_STRING_DEF bool sp_string_view_has_prefix(SP_StringView sv, SP_StringView prefix)
{
    if (prefix.len == 0) return true;
    if (sv.len < prefix.len) return false;
    return memcmp(sv.data, prefix.data, prefix.len) == 0;
}

SP_STRING_DEF SP_StringView sp_string_view_trim_suffix(SP_StringView sv, SP_StringView suffix)
{
    if (sp_string_view_has_suffix(sv, suffix)) {
        return (SP_StringView) { .data = sv.data, .len = sv.len - suffix.len };
    }
    return sv;
}

SP_STRING_DEF SP_StringView sp_string_view_trim_prefix(SP_StringView sv, SP_StringView prefix)
{
    if (sp_string_view_has_prefix(sv, prefix)) {
        return (SP_StringView) { .data = sv.data + prefix.len, .len = sv.len - prefix.len };
    }
    return sv;
}

SP_STRING_DEF sp_i64 sp_string_view_index(SP_StringView sv, SP_StringView substr)
{
    if (substr.len == 0) return 0;
    if (substr.len > sv.len) return -1;
    if (sv.data == NULL || substr.data == NULL) return -1;
    sp_u8 *cur = sv.data;
    sp_u8 *sv_end = sv.data + sv.len;
    while (true) {
        cur = (sp_u8 *)memchr(cur, substr.data[0], (size_t)(sv_end - cur));
        if (cur == NULL || (sp_u64)(sv_end - cur) < substr.len) return -1;
        if (substr.len == 1 || (memcmp(cur, substr.data, substr.len)) == 0) {
            return (sp_i64)(cur - sv.data);
        }
        cur++;
    }
    return -1;
}

SP_STRING_DEF sp_i64 sp_string_view_index_from_offset(SP_StringView sv, sp_u64 offset, SP_StringView substr)
{
    if (sv.data == NULL || substr.data == NULL) return -1;
    if (offset > sv.len || sv.len - offset < substr.len) return -1;
    if (substr.len == 0) return (sp_i64)offset;
    sp_u8 *cur = sv.data + offset;
    sp_u8 *sv_end = sv.data + sv.len;
    while (true) {
        cur = (sp_u8 *)memchr(cur, substr.data[0], (size_t)(sv_end - cur));
        if (cur == NULL || (sp_u64)(sv_end - cur) < substr.len) return -1;
        if (substr.len == 1 || (memcmp(cur, substr.data, substr.len)) == 0) {
            return (sp_i64)(cur - sv.data);
        }
        cur++;
    }
    return -1;
}

SP_STRING_DEF sp_i64 sp_string_view_last_index(SP_StringView sv, SP_StringView substr)
{
    if (substr.len == 0) return (sp_i64)sv.len;
    sp_i64 last_index = -1;
    if (substr.len > sv.len) return last_index;
    if (sv.data == NULL || substr.data == NULL) return last_index;
    sp_u8 *cur = sv.data;
    sp_u8 *sv_end = sv.data + sv.len;
    while (true) {
        cur = (sp_u8 *)memchr(cur, substr.data[0], (size_t)(sv_end - cur));
        if (cur == NULL || (sp_u64)(sv_end - cur) < substr.len) return last_index;
        if (substr.len == 1 || (memcmp(cur, substr.data, substr.len)) == 0) {
            last_index = (sp_i64)(cur - sv.data);
        }
        cur++;
    }
    return last_index;
}

SP_STRING_DEF sp_i64 sp_string_view_count(SP_StringView sv, SP_StringView substr)
{
    if (substr.len == 0) return (sp_i64)sv.len + 1;
    sp_i64 count = 0;
    if (substr.len > sv.len) return count;
    if (sv.data == NULL || substr.data == NULL) return count;
    sp_u8 *cur = sv.data;
    sp_u8 *sv_end = sv.data + sv.len;
    while (true) {
        cur = (sp_u8 *)memchr(cur, substr.data[0], (size_t)(sv_end - cur));
        if (cur == NULL || (sp_u64)(sv_end - cur) < substr.len) return count;
        if (substr.len == 1 || (memcmp(cur, substr.data, substr.len)) == 0) {
            count++;
            cur += substr.len;
        } else {
            cur++;
        }
    }
    return count;
}

SP_STRING_DEF bool sp_string_view_contains(SP_StringView sv, SP_StringView substr)
{
    return sp_string_view_index(sv, substr) >= 0;
}

SP_STRING_DEF sp_i64 sp_string_view_byte_index(SP_StringView sv, sp_u8 b)
{
    if (sv.data == NULL) return -1;
    sp_u8 *cur = (sp_u8 *)memchr(sv.data, b, sv.len);
    if (cur == NULL) return -1;
    return (sp_i64)(cur - sv.data);
}

SP_STRING_DEF bool sp_string_view_contains_byte(SP_StringView sv, sp_u8 b)
{
    return sp_string_view_byte_index(sv, b) >= 0;
}

SP_STRING_DEF SP_StringView sp_string_view_trim_space(SP_StringView sv)
{
    if (sv.data == NULL || sv.len == 0) return sv;
    sp_u8 *left = sv.data;
    sp_u8 *right = sv.data + sv.len;
    while (left < right && sp_is_space(left[0])) left++;
    while (right > left && sp_is_space(right[-1])) right--;
    return (SP_StringView) { .data = left, .len = (sp_u64)(right - left) };
}

SP_STRING_DEF SP_StringView sp_string_view_trim_left(SP_StringView sv, SP_StringView cutset)
{
    if (sv.data == NULL || cutset.data == NULL) return (SP_StringView) { 0 };
    sp_u8 *left = sv.data;
    while (left < sv.data + sv.len && sp_string_view_contains_byte(cutset, *left)) left++;
    return (SP_StringView) { .data = left, .len = sv.len - (sp_u64)(left - sv.data) };
}

SP_STRING_DEF SP_StringView sp_string_view_trim_right(SP_StringView sv, SP_StringView cutset)
{
    if (sv.data == NULL || cutset.data == NULL) return (SP_StringView) { 0 };
    sp_u8 *right = sv.data + sv.len;
    while (right > sv.data && sp_string_view_contains_byte(cutset, right[-1])) right--;
    return (SP_StringView) { .data = sv.data, .len = (sp_u64)(right - sv.data) };
}

SP_STRING_DEF SP_StringView sp_string_view_trim(SP_StringView sv, SP_StringView cutset)
{
    return sp_string_view_trim_right(sp_string_view_trim_left(sv, cutset), cutset);
}

SP_STRING_DEF bool sp_string_view_is_empty(SP_StringView sv)
{
    return sv.data == NULL || sv.len == 0;
}

SP_STRING_DEF SP_StringViewList sp_string_view_split(void *ctx, SP_StringView sv, SP_StringView sep)
{
    SP_StringViewList svs = { 0 };
    if (sp_string_view_is_empty(sv) && sp_string_view_is_empty(sep)) return svs;
    if (!(sp_string_view_contains(sv, sep) || sp_string_view_is_empty(sep))) {
        sp_dyna_grow(ctx, &svs, 1);
        sp_dyna_append(ctx, &svs, sv);
        return svs;
    }
    if (sp_string_view_is_empty(sep)) {
        sp_dyna_grow(ctx, &svs, sv.len);
        for (sp_u64 i = 0; i < sv.len; i++) {
            sp_dyna_append(ctx, &svs, ((SP_StringView) { .data = &sv.data[i], .len = 1 }));
        }
        return svs;
    }
    sp_u64 n = (sp_u64)sp_string_view_count(sv, sep) + 1;
    sp_dyna_grow(ctx, &svs, n);
    sp_i64 next = -1;
    sp_u64 prev = 0;
    while (true) {
        next = sp_string_view_index_from_offset(sv, prev, sep);
        if (next == -1) {
            sp_dyna_append(ctx, &svs, ((SP_StringView) { .data = sv.data + prev, .len = sv.len - prev }));
            break;
        }
        sp_dyna_append(ctx, &svs, ((SP_StringView) { .data = sv.data + prev, .len = (sp_u64)next - prev }));
        prev = (sp_u64)next + sep.len;
    }
    return svs;
}
#endif // SP_STRING_IMPLEMENTATION_GUARD_
#endif // SP_STRING_IMPLEMENTATION

#ifndef SP_STRING_STRIP_PREFIX_GUARD_
#define SP_STRING_STRIP_PREFIX_GUARD_
#ifndef SP_STRING_NOSTRIP_PREFIX
#define String                        SP_String
#define StringView                    SP_StringView
#define StringList                    SP_StringList
#define StringViewList                SP_StringViewList
#define SView                         SP_SView
#define SViewC                        SP_SViewC
#define SViewLit                      SP_SViewLit
#define SViewBuf                      SP_SViewBuf
#define STR_FMT                       SP_STR_FMT
#define STR_ARG                       SP_STR_ARG
#define string_create                 sp_string_create
#define string_createf                sp_string_createf
#define string_destroy                sp_string_destroy
#define string_is_empty               sp_string_is_empty
#define string_from_string_view       sp_string_from_string_view
#define string_copy                   sp_string_copy
#define string_to_lower               sp_string_to_lower
#define string_to_upper               sp_string_to_upper
#define string_to_title               sp_string_to_title
#define string_join                   sp_string_join
#define string_view_join              sp_string_view_join
#define string_from_buffer            sp_string_from_buffer
#define string_view_from_string       sp_string_view_from_string
#define string_view_from_cstring      sp_string_view_from_cstring
#define string_view_from_buffer       sp_string_view_from_buffer
#define string_view_compare           sp_string_view_compare
#define string_view_compare_icase     sp_string_view_compare_icase
#define string_view_has_suffix        sp_string_view_has_suffix
#define string_view_has_prefix        sp_string_view_has_prefix
#define string_view_trim_suffix       sp_string_view_trim_suffix
#define string_view_trim_prefix       sp_string_view_trim_prefix
#define string_view_index             sp_string_view_index
#define string_view_index_from_offset sp_string_view_index_from_offset
#define string_view_last_index        sp_string_view_last_index
#define string_view_count             sp_string_view_count
#define string_view_contains          sp_string_view_contains
#define string_view_byte_index        sp_string_view_byte_index
#define string_view_contains_byte     sp_string_view_contains_byte
#define string_view_trim_space        sp_string_view_trim_space
#define string_view_trim_left         sp_string_view_trim_left
#define string_view_trim_right        sp_string_view_trim_right
#define string_view_trim              sp_string_view_trim
#define string_view_is_empty          sp_string_view_is_empty
#define string_view_split             sp_string_view_split
#endif // SP_STRING_NOSTRIP_PREFIX
#endif // SP_STRING_STRIP_PREFIX_GUARD_
