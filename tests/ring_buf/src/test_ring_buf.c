/*
 * Ring Buffer Module - Homework Test Skeleton
 *
 * test_fresh_state is provided as a worked example. Fill in the remaining
 * 7 ZTEST bodies according to TEST_SPEC.md. Stubs call ztest_test_skip()
 * so the binary builds and runs cleanly before each test is implemented.
 *
 * Run:
 *   west twister -T tests/ring_buf -p native_sim
 */

#include <zephyr/ztest.h>
#include <errno.h>

#include "ring_buf.h"

/*
 * Shared before hook: every suite reinitialises the ring buffer with a
 * capacity of 4 so tests start from a clean, known state. Capacity 4 is
 * enough to exercise FIFO order (push 1, 2, 3) and overflow (full at 4).
 */
static void before(void *f)
{
	ARG_UNUSED(f);
	rb_init(4);
}

/*
 * ============================================================================
 * Test Suite: ring_buf_init
 *
 * Initial state and re-initialization behaviour.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_init, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_init, test_fresh_state)
{
	zassert_true(rb_is_empty(), "Fresh buffer must be empty");
	zassert_equal(rb_count(), 0, "Fresh buffer count must be 0");
}

ZTEST(ring_buf_init, test_reinit_clears_state)
{
	zassert_ok(rb_push(99), "Push before reinit must succeed");
	zassert_ok(rb_init(4), "Reinit must succeed");

	zassert_true(rb_is_empty(), "Reinitialized buffer must be empty");
	zassert_equal(rb_count(), 0, "Reinitialized buffer count must be 0");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_push_pop
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_push_pop, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_push_pop, test_single_push_pop)
{
	int v = 0;

	zassert_ok(rb_push(42), "Push must succeed");
	zassert_ok(rb_pop(&v), "Pop must succeed");
	zassert_equal(v, 42, "Popped value must match pushed value 42");
	zassert_true(rb_is_empty(), "Buffer must be empty after single pop");
}

ZTEST(ring_buf_push_pop, test_fifo_order)
{
	int v = 0;

	zassert_ok(rb_push(1), "First push must succeed");
	zassert_ok(rb_push(2), "Second push must succeed");
	zassert_ok(rb_push(3), "Third push must succeed");

	zassert_ok(rb_pop(&v), "First pop must succeed");
	zassert_equal(v, 1, "First popped value must be 1");

	zassert_ok(rb_pop(&v), "Second pop must succeed");
	zassert_equal(v, 2, "Second popped value must be 2");

	zassert_ok(rb_pop(&v), "Third pop must succeed");
	zassert_equal(v, 3, "Third popped value must be 3");

	zassert_true(rb_is_empty(), "Buffer must be empty after popping all elements");
}

ZTEST(ring_buf_push_pop, test_push_full_returns_enospc)
{
	for (int i = 1; i <= 4; i++) {
		zassert_ok(rb_push(i), "Push %d within capacity must succeed", i);
	}

	zassert_true(rb_is_full(), "Buffer must report full at capacity 4");
	zassert_equal(rb_push(99), -ENOSPC, "Push on full buffer must return -ENOSPC");
	zassert_equal(rb_count(), 4, "Rejected push must not change count");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_boundaries
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_boundaries, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_boundaries, test_peek_does_not_consume)
{
	int v = 0;

	zassert_ok(rb_push(7), "Push must succeed");

	zassert_ok(rb_peek(&v), "First peek must succeed");
	zassert_equal(v, 7, "First peek must yield 7");

	v = 0;
	zassert_ok(rb_peek(&v), "Second peek must succeed");
	zassert_equal(v, 7, "Second peek must still yield 7");

	zassert_equal(rb_count(), 1, "Peek must not consume elements");
}

ZTEST(ring_buf_boundaries, test_pop_null_returns_einval)
{
	zassert_equal(rb_pop(NULL), -EINVAL, "rb_pop(NULL) must return -EINVAL");
}

ZTEST(ring_buf_boundaries, test_is_full_after_fill)
{
	for (int i = 1; i <= 4; i++) {
		zassert_ok(rb_push(i), "Push %d within capacity must succeed", i);
	}

	zassert_true(rb_is_full(), "Buffer must be full after 4 pushes");
	zassert_equal(rb_count(), 4, "Buffer count must be 4 after 4 pushes");
}