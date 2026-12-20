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
#include <assert.h>

#define SP_BUFFER_IMPLEMENTATION
#define SP_UTILS_IMPLEMENTATION
#include "../sp_buffer.h"

void test_buffer_create(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    assert(buf->capacity == SP_BUFFER_INIT_CAP);
    assert(buf->size == 0);
    assert(buf->offset == 0);
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_capacity_reserve(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    u64  capacity = SP_BUFFER_INIT_CAP * 4;
    bool res = sp__buffer_capacity_reserve(buf, capacity);
    assert(res);
    assert(buf->capacity == capacity);
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_append(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    char *data = "Hello, World";
    bool  res = buffer_append(buf, data, strlen(data));
    assert(res);
    assert(memcmp(buf->ptr, data, buf->size) == 0);
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_appendf(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    bool res = buffer_appendf(buf, "Hello, World %d", 1337);
    assert(res);
    assert(memcmp(buf->ptr, "Hello, World 1337", buf->size) == 0);
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_write(void)
{

    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    char *data = "Hello, World";
    bool  res = buffer_append(buf, data, strlen(data));
    assert(res);
    assert(memcmp(buf->ptr, data, buf->size) == 0);
    data = "Foo Bar";
    res = buffer_write(buf, data, strlen(data));
    assert(memcmp(buf->ptr, data, buf->size) == 0);
    assert(res);
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_writef(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    char *data = "Hello, World";
    bool  res = buffer_append(buf, data, strlen(data));
    assert(res);
    assert(memcmp(buf->ptr, data, buf->size) == 0);
    res = buffer_writef(buf, "Foo Bar %d", 1337);
    assert(memcmp(buf->ptr, "Foo Bar 1337", buf->size) == 0);
    assert(res);
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_read_byte(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    char *data = "Hello, World";
    bool  res = buffer_append(buf, data, strlen(data));
    assert(res);
    char c;
    for (u64 i = 0; i < strlen(data); i++) {
        c = buffer_read_byte(buf);
        assert(c == data[i]);
    }
    assert(buf->offset == strlen(data));
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_peek_byte(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    char *data = "Hello, World";
    bool  res = buffer_append(buf, data, strlen(data));
    assert(res);
    char c;
    for (u64 i = 0; i < strlen(data); i++) {
        c = buffer_peek_byte(buf);
        assert(c == data[i]);
        buffer_read_advance(buf);
    }
    assert(buf->offset == strlen(data));
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_at_eof(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    char *data = "Hello, World";
    bool  res = buffer_append(buf, data, strlen(data));
    assert(res);
    char c;
    for (u64 i = 0; i < strlen(data); i++) {
        c = buffer_read_byte(buf);
        assert(c == data[i]);
    }
    assert(buf->offset == strlen(data));
    c = buffer_read_byte(buf);
    assert(c == EOF);
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_grow(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    assert(buf->capacity == SP_BUFFER_INIT_CAP);
    buffer_grow(buf, SP_BUFFER_INIT_CAP + 1 / 2);
    assert(buf->capacity == SP_BUFFER_INIT_CAP);
    buffer_grow(buf, SP_BUFFER_INIT_CAP * 2);
    assert(buf->capacity == SP_BUFFER_INIT_CAP * 2);
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_move_unread_bytes(void)
{
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    char  *data = "Hello, World";
    size_t data_len = strlen(data);
    bool   res = buffer_append(buf, data, data_len);
    assert(res);
    char   c;
    size_t unread = strlen("World");
    for (u64 i = 0; i < data_len - unread; i++) {
        c = buffer_read_byte(buf);
        assert(c == data[i]);
    }
    assert(buf->offset == data_len - unread);
    buffer_move_unread_bytes(buf);
    assert(buf->offset == 0);
    assert(memcmp(buf->ptr, "World", buf->size) == 0);
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_index(void)
{
    const char *input[] = {
        "",
        "",
        "",
        "a",
        "a",
        "",
        "a",
        "a",
        "a",
        "A",
        "abc",
        "a",
        "abc",
        "b",
        "abc",
        "c",
        "abc",
        "abc",
        "abc",
        "abcd",
        "abcabc",
        "abc",
        "abcabc",
        "bca",
        "aaa",
        "aa",
        "aaaa",
        "aa",
        "Hello, World",
        "o",
        "Hello, World",
        "hello",
        "Hello, World",
        "World",
        "tab\there",
        "\t",
        "line\r\n",
        "\r\n",
        "\xff\xfe\xff",
        "\xff",
        "abab",
        "",
        "ababab",
        "bab",
    };

    const int expected[] = {
        0,
        -1,
        0,
        0,
        -1,
        0,
        1,
        2,
        0,
        -1,
        0,
        1,
        0,
        0,
        4,
        -1,
        7,
        3,
        4,
        0,
        0,
        1,
    };
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    for (size_t i = 0, j = 0; i + 1 < sizeof(input) / sizeof(input[0]); i += 2, j++) {
        buffer_write(buf, input[i], strlen(input[i]));
        assert(buffer_index(buf, input[i + 1], strlen(input[i + 1])) == expected[j]);
    }
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_index_from_offset(void)
{
    const char *input[] = {
        "",
        "",
        "",
        "",
        "",
        "a",
        "abc",
        "",
        "abc",
        "",
        "abc",
        "",
        "abc",
        "",
        "abc",
        "a",
        "abc",
        "a",
        "abc",
        "b",
        "abc",
        "b",
        "abc",
        "c",
        "abc",
        "c",
        "abcabc",
        "abc",
        "abcabc",
        "abc",
        "abcabc",
        "abc",
        "abcabc",
        "abc",
        "aaaa",
        "aa",
        "aaaa",
        "aa",
        "aaaa",
        "aa",
        "ababab",
        "bab",
        "Hello, World",
        "o",
        "Hello, World",
        "hello",
        "abc",
        "abc",
        "abc",
        "a",
        "tab\ta\tb",
        "\t",
        "abc",
        "bcd",
    };
    const u64 input_indexes[] = {
        0,
        1,
        0,
        0,
        2,
        3,
        4,
        0,
        1,
        1,
        2,
        2,
        3,
        0,
        1,
        3,
        4,
        1,
        2,
        3,
        2,
        5,
        0,
        1,
        100,
        4,
        1,
    };
    const i64 expected[] = {
        0,
        -1,
        -1,
        0,
        2,
        3,
        -1,
        0,
        -1,
        1,
        -1,
        2,
        -1,
        0,
        3,
        3,
        -1,
        1,
        2,
        -1,
        3,
        8,
        -1,
        -1,
        -1,
        5,
        -1,
    };
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    for (size_t i = 0, j = 0; i + 1 < sizeof(input) / sizeof(input[0]); i += 2, j++) {
        buffer_write(buf, input[i], strlen(input[i]));
        assert(buffer_index_from_offset(buf, input_indexes[j], input[i + 1], strlen(input[i + 1])) == expected[j]);
    }
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void test_buffer_last_index(void)
{
    const char *input[] = {
        "",
        "",
        "",
        "a",
        "a",
        "",
        "a",
        "a",
        "a",
        "A",
        "abc",
        "a",
        "abc",
        "b",
        "abc",
        "c",
        "abc",
        "abc",
        "abc",
        "abcd",
        "abcabc",
        "abc",
        "abcabc",
        "bca",
        "aaa",
        "aa",
        "aaaa",
        "aa",
        "Hello, World",
        "o",
        "Hello, World",
        "hello",
        "Hello, World",
        "World",
        "tab\there",
        "\t",
        "line\r\n",
        "\r\n",
        "\xff\xfe\xff",
        "\xff",
        "abab",
        "",
        "ababab",
        "bab",
    };

    const int expected[] = {
        0,
        -1,
        1,
        0,
        -1,
        0,
        1,
        2,
        0,
        -1,
        3,
        1,
        1,
        2,
        8,
        -1,
        7,
        3,
        4,
        2,
        4,
        3,
    };
    Buffer *buf = buffer_create(NULL, 0);
    assert(buf->ptr != NULL);
    for (size_t i = 0, j = 0; i + 1 < sizeof(input) / sizeof(input[0]); i += 2, j++) {
        buffer_write(buf, input[i], strlen(input[i]));
        assert(buffer_last_index(buf, input[i + 1], strlen(input[i + 1])) == expected[j]);
    }
    buffer_destroy(buf);
    printf("%s PASSED\n", __func__);
}

void run_buffer_tests(void)
{
    test_buffer_create();
    test_buffer_capacity_reserve();
    test_buffer_append();
    test_buffer_appendf();
    test_buffer_write();
    test_buffer_writef();
    test_buffer_read_byte();
    test_buffer_peek_byte();
    test_buffer_at_eof();
    test_buffer_grow();
    test_buffer_move_unread_bytes();
    test_buffer_index();
    test_buffer_index_from_offset();
    test_buffer_last_index();
}
