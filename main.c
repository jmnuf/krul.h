#include <stdio.h>
#include <string.h>

#include "krul.h"

typedef struct {
  const char *data;
  size_t len;
} String_View;
typedef void (*Test)(void);

bool sv_eq_zstr(String_View sv, const char *zstr) {
  if (!zstr) return sv.data == zstr;
  size_t zstr_len = strlen(zstr);
  if (sv.len != zstr_len) return false;
  for (size_t i = 0; i < sv.len; ++i) {
    if (sv.data[i] != zstr[i]) return false;
  }
  return true;
}

void test_example_1(void) {
  Krul_Tepes _kt = krul_tepes_start("Example1");
  Krul_Tepes *kt = &_kt;

  krul_scope_start(kt, "Simp Math");
  krul_expect_equal(kt, 2 + 1, 3);
  krul_expect_not_equal(kt, 2 + 1, 21);
  krul_scope_end(kt);

  krul_scope_start(kt, "ZString");
  const char *a = "foo";
  krul_expect_zstr(kt, a, "bar");
  const char *b = "foo";
  krul_expect_zstr(kt, a, b);
  krul_scope_end(kt);

  krul_tepes_end(kt);
}

void example_2(void) {
  Krul_Tepes _kt = krul_tepes_start("Example2");
  Krul_Tepes *kt = &_kt;
  String_View sv;

  krul_scope_start(kt, "cmp(String_View, const char*)"); {
    const char *zstr = "Hello, World";
    size_t back_len = strlen(zstr);
    sv.data = zstr;
    sv.len = 5;
    krul_requires(kt, sv_eq_zstr(sv, "Hello"));

    sv.data = zstr + 7;
    krul_requires(kt, sv_eq_zstr(sv, "World"));

    sv.data = zstr;
    sv.len = back_len;
    krul_requires(kt, sv_eq_zstr(sv, zstr));
  } krul_scope_end(kt);

  krul_tepes_end(kt);
}

int main(void) {
  Test tests[] = {
    test_example_1,
    example_2,
  };
  size_t tests_count = sizeof(tests)/sizeof(tests[0]);
  for (size_t i = 0; i < tests_count; ++i) {
    tests[i]();
  }

  return 0;
}

#define KRUL_IMPLEMENTATION
#include "krul.h"
