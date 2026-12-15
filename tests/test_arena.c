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
#define SP_ARENA_IMPLEMENTATION
#include "../sp_arena.h"

void test_arena_create(void)
{
    Arena *arena = sp_arena_create(MiB(5), MiB(1));
    u32    page_size = sp__get_page_size();
    assert(arena->res_size % page_size == 0);
    assert(arena->cmt_chunk_size % page_size == 0);
    assert(arena->cmt_pos == arena->cmt_chunk_size);
    assert(arena->pos == SP_ARENA_HEADER_SIZE);
    sp_arena_destroy(arena);
    printf("%s PASSED\n", __func__);
}

void test_arena_push(void)
{
    Arena *arena = arena_create(MiB(5), MiB(1));
    struct Foo {
        int  a;
        bool b;
    };
    u64 old_pos = align_up_pow2(arena->pos, SP_ALIGNOF(struct Foo));
    u64 old_cmt_pos = arena->cmt_pos;

    struct Foo *foo = (struct Foo *)sp_arena_push_aligned(arena, sizeof(struct Foo), SP_ALIGNOF(struct Foo), false);
    assert(foo != NULL);
    assert(arena->pos == old_pos + sizeof(struct Foo));
    assert(arena->cmt_pos == old_cmt_pos);
    sp_arena_destroy(arena);
    printf("%s PASSED\n", __func__);
}

void run_arena_tests(void)
{
    test_arena_create();
    test_arena_push();
}
