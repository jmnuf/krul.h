#ifndef _KRUL_TEPES_TESTER_H
#define _KRUL_TEPES_TESTER_H

#include <stddef.h>
#include <stdbool.h>

#ifndef KRUL_TEPES_SUCCESS_MESSAGE
#  define KRUL_TEPES_SUCCESS_MESSAGE "Kruel praises 「偉い偉い」"
#endif
#ifndef KRUL_TEPES_FAILURE_MESSAGE
#  define KRUL_TEPES_FAILURE_MESSAGE "Kruel sneers 「クズ」"
#endif

typedef struct {
  const char *label;
  size_t checks_passed;
  size_t checks_done;
  size_t scope_level;
  bool quit_early;
} Krul_Tepes;

void krul_log(const char *fmt, ...);

Krul_Tepes krul_tepes_start(const char *label);
bool krul_tepes_end(const Krul_Tepes *kt);
void krul_scope_start(Krul_Tepes *kt, const char *label);
void krul_scope_end(Krul_Tepes *kt);
void krul_early_quit(Krul_Tepes *kt);

bool krul_labeled_expect(Krul_Tepes *kt, const char *label, bool expr);

bool krul_labeled_expect_zstr(Krul_Tepes *kt, const char *label, const char *expected, const char *received);


#define KRUL_TEPES__STR_IMPL(x) #x
#define KRUL_TEPES_STR(x) KRUL_TEPES__STR_IMPL(x)

#define krul_expect(kt, expr) krul_labeled_expect(kt, KRUL_TEPES_STR(expr), (expr))
#define krul_expect_equal(kt, a, b) krul_labeled_expect(kt, KRUL_TEPES_STR(a == b), (a) == (b))
#define krul_expect_not_equal(kt, a, b) krul_labeled_expect(kt, KRUL_TEPES_STR(a != b), (a) != (b))
#define krul_expect_zstr(kt, exp, rcv) krul_labeled_expect_zstr((kt), NULL, (exp), (rcv))
#define krul_requires(kt, expr) do {                            \
  if (!krul_expect(kt, expr)) {                                 \
    krul_log("%*sKrul is displeased", (kt)->scope_level*2, ""); \
    (kt)->quit_early = true;                                    \
    return;                                                     \
  }                                                             \
} while (0)
#define krul_run_test(t, name) do { t = krul_tepes_start(#name); test_ ## name(&t); } while (0)
#define krul_run(t, fn) (t = krul_tepes_start(#fn), fn(&t))

#endif// _KRUL_TEPES_TESTER_H


#if defined(KRUL_IMPLEMENTATION) && !defined(__KRUL_IMPLEMENTATION_H)
#define __KRUL_IMPLEMENTATION_H

#include <stdio.h>
#include <string.h>
#include <stdarg.h>

void krul_log(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vfprintf(stderr, fmt, ap);
  va_end(ap);
  fputc('\n', stderr);
}

const char *_krul_tepes__ansi_result(bool passed) {
  if (passed) return "\x1b[32m"KRUL_TEPES_SUCCESS_MESSAGE"\x1b[39m";
  return "\x1b[31m"KRUL_TEPES_FAILURE_MESSAGE"\x1b[39m";
}

Krul_Tepes krul_tepes_start(const char *label) {
  Krul_Tepes test = {0};
  test.label = label;
  test.scope_level = 1;
  krul_log("Test Start %s:", label);
  return test;
}

bool krul_tepes_end(const Krul_Tepes *test) {
  if (test->checks_done == 0) {
    krul_log("Test End: %s - Krul Tepes labels you useless", test->label);
    return false;
  }


  bool passed = test->checks_done == test->checks_passed;
  if (test->scope_level != 1) {
    krul_log("  Unclosed Scopes(%zu): Krul deems you incomplete", test->scope_level);
    passed = false;
  }
  if (test->quit_early) krul_log("  Quited Early");
  krul_log("  Checks Passed: %zu/%zu", test->checks_passed, test->checks_done);
  krul_log("Test End: %s - %s", test->label, _krul_tepes__ansi_result(passed));
  return passed;
}

void krul_scope_start(Krul_Tepes *test, const char *label) {
  krul_log("%*s>ScopeStart %s:", test->scope_level*2, "", label);
  test->scope_level += 1;
}
void krul_scope_end(Krul_Tepes *test) {
  if (test->scope_level == 1) {
    krul_log("%*s[WARNING] Attempting to close a scope when none is open", test->scope_level*2, "");
    return;
  }
  test->scope_level -= 1;
  krul_log("%*s<ScopeEnd", test->scope_level*2, "");
}

void krul_early_quit(Krul_Tepes *test) {
  test->quit_early = true;
}

bool krul_labeled_expect(Krul_Tepes *test, const char *label, bool expr) {
  if (test->quit_early) return true;

  test->checks_done += 1;
  if (expr) {
    test->checks_passed += 1;
  }
  krul_log("%*s%s: %s", test->scope_level*2, "", label, _krul_tepes__ansi_result(expr));
  return expr;
}

bool krul_labeled_expect_zstr(Krul_Tepes *test, const char *label, const char *expected, const char *received) {
  if (test->quit_early) return true;

  bool is_eq;

  if (expected != NULL && received != NULL) {
    is_eq = strcmp(expected, received) == 0;
  } else { // TODO: Think of a better idea of how to resolve when one of them is NULL
    is_eq = expected == received;
  }

  test->checks_done += 1;

  size_t n = test->scope_level*2;
  if (is_eq) {
    test->checks_passed += 1;
    if (!label) {
      krul_log("%*szstr_eq(`%s`, `%s`): %s", n, " ", expected, received, _krul_tepes__ansi_result(is_eq));
    } else {
      krul_log("%*s%s: %s", n, " ", label, _krul_tepes__ansi_result(is_eq));
    }
  } else {
    if(!label) {
      krul_log("%*szstr_eq(`%s`, `%s`): %s\n%*s  Expected: %s\n%*s  Received: %s",
      n, " ", expected, received, _krul_tepes__ansi_result(is_eq),
      n, " ", expected, n, " ", received);
    } else {
      krul_log("%*s%s: %s\n%*s  Expected: %s\n%*s  Received: %s",
      n, " ", label, _krul_tepes__ansi_result(is_eq),
      n, " ", expected, n, " ", received);
    }
  }

  return is_eq;
}

#endif// KRUL_IMPLEMENTATION
