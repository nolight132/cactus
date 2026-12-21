#pragma once

#undef NDEBUG
#include <assert.h>
#include <float.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline void assert_eq_header_(const char* got_expr, const char* want_expr, const char* file,
									 int line) {
	fprintf(stderr, "%s:%d: assert_eq(%s, %s)\n", file, line, got_expr, want_expr);
}

static inline void assert_eq_int_(intmax_t got, intmax_t want, const char* got_expr,
								  const char* want_expr, const char* file, int line) {
	if (got != want) {
		assert_eq_header_(got_expr, want_expr, file, line);
		fprintf(stderr, "  got:  %" PRIdMAX "\n  want: %" PRIdMAX "\n", got, want);
		abort();
	}
}

static inline void assert_eq_uint_(uintmax_t got, uintmax_t want, const char* got_expr,
								   const char* want_expr, const char* file, int line) {
	if (got != want) {
		assert_eq_header_(got_expr, want_expr, file, line);
		fprintf(stderr, "  got:  %" PRIuMAX "\n  want: %" PRIuMAX "\n", got, want);
		abort();
	}
}

static inline void assert_eq_float_(long double got, long double want, const char* got_expr,
									const char* want_expr, const char* file, int line) {
	if (got != want) {
		assert_eq_header_(got_expr, want_expr, file, line);
		fprintf(stderr, "  got:  %.*Lg\n  want: %.*Lg\n", DBL_DECIMAL_DIG, got, DBL_DECIMAL_DIG,
				want);
		abort();
	}
}

static inline void assert_eq_str_(const char* got, const char* want, const char* got_expr,
								  const char* want_expr, const char* file, int line) {
	bool equal = (!got || !want) ? got == want : strcmp(got, want) == 0;
	if (!equal) {
		assert_eq_header_(got_expr, want_expr, file, line);
		fprintf(stderr, got ? "  got:  \"%s\"\n" : "  got:  %s\n", got ? got : "NULL");
		fprintf(stderr, want ? "  want: \"%s\"\n" : "  want: %s\n", want ? want : "NULL");
		abort();
	}
}

static inline void assert_eq_ptr_(const void* got, const void* want, const char* got_expr,
								  const char* want_expr, const char* file, int line) {
	if (got != want) {
		assert_eq_header_(got_expr, want_expr, file, line);
		fprintf(stderr, "  got:  %p\n  want: %p\n", got, want);
		abort();
	}
}

#define assert_eq(got, want)                                                                       \
	_Generic((got),                                                                                \
		char*: assert_eq_str_,                                                                     \
		const char*: assert_eq_str_,                                                               \
		bool: assert_eq_uint_,                                                                     \
		char: assert_eq_int_,                                                                      \
		signed char: assert_eq_int_,                                                               \
		short: assert_eq_int_,                                                                     \
		int: assert_eq_int_,                                                                       \
		long: assert_eq_int_,                                                                      \
		long long: assert_eq_int_,                                                                 \
		unsigned char: assert_eq_uint_,                                                            \
		unsigned short: assert_eq_uint_,                                                           \
		unsigned int: assert_eq_uint_,                                                             \
		unsigned long: assert_eq_uint_,                                                            \
		unsigned long long: assert_eq_uint_,                                                       \
		float: assert_eq_float_,                                                                   \
		double: assert_eq_float_,                                                                  \
		long double: assert_eq_float_,                                                             \
		default: assert_eq_ptr_)(got, want, #got, #want, __FILE__, __LINE__)

typedef struct TestCase {
	const char* name;
	void (*fn)(void);
} TestCase;

static inline int run_cases(int argc, char** argv, const TestCase* cases, size_t count) {
	if (argc != 2) {
		fprintf(stderr, "usage: %s <case>\n", argv[0]);
		return 1;
	}
	for (size_t i = 0; i < count; i++) {
		if (strcmp(argv[1], cases[i].name) == 0) {
			cases[i].fn();
			return 0;
		}
	}
	fprintf(stderr, "unknown case: %s\n", argv[1]);
	return 1;
}

// https://www.scs.stanford.edu/~dm/blog/va-opt.html
#define EXPAND(...) EXPAND4(EXPAND4(EXPAND4(EXPAND4(__VA_ARGS__))))
#define EXPAND4(...) EXPAND3(EXPAND3(EXPAND3(EXPAND3(__VA_ARGS__))))
#define EXPAND3(...) EXPAND2(EXPAND2(EXPAND2(EXPAND2(__VA_ARGS__))))
#define EXPAND2(...) EXPAND1(EXPAND1(EXPAND1(EXPAND1(__VA_ARGS__))))
#define EXPAND1(...) __VA_ARGS__
#define PARENS ()
#define FOR_EACH(macro, ...) __VA_OPT__(EXPAND(FOR_EACH_HELPER(macro, __VA_ARGS__)))
#define FOR_EACH_HELPER(macro, first, ...)                                                         \
	macro(first) __VA_OPT__(FOR_EACH_AGAIN PARENS(macro, __VA_ARGS__))
#define FOR_EACH_AGAIN() FOR_EACH_HELPER

#define TEST_CASE_ENTRY(fn) {#fn, fn},

#define TEST_CASES(...)                                                                            \
	int main(int argc, char** argv) {                                                              \
		static const TestCase cases[] = {FOR_EACH(TEST_CASE_ENTRY, __VA_ARGS__)};                  \
		return run_cases(argc, argv, cases, sizeof cases / sizeof cases[0]);                       \
	}
