# Krul

Named after [Krul Tepes from Owari no Seraph](https://myanimelist.net/character/112559/Krul_Tepes?q=krul%20tepes&cat=character) this is a smol testing library written in C for simple test cases.

This was done cause I felt like I needed something small and I kept kinda re-creating this in bad ways so I sat down to properly think of what I want and this came out. You might end up seeing it in some of my other projects (unless you're seeing this so early that I haven't put into anything). Also this is my cry for help to ask for another season of Owari no Seraph


## Usage
Uses the [nob.h](https://github.com/tsoding/nob.h) build system so you must bootstrap the build system to run the example.
```term
$ cc -o nob nob.c
$ ./nob run
```

Krul gives you very little helpers and doesn't do anything fancy for the sake of keeping everything simple and dumb. So you can write your tests in the following style:
```c
bool is_even(int x) { return x % 2 == 0; }

void test_is_even(void) {
  Krul_Tepes kt = krul_tepes_start("Is Even");

  krul_scope_start(&kt, "Even Checks"); {
    krul_expect(&kt, is_even(6));
    krul_expect(&kt, is_even(420));
    krul_expect(&kt, is_even(12846));
  } krul_scope_end(&kt);

  krul_scope_start(&kt, "Odd Checks"); {
    krul_expect(&kt, !is_even(9));
    krul_expect(&kt, !is_even(69));
    krul_expect(&kt, !is_even(64821));
  } krul_scope_end(&kt);

  krul_tepes_end(&kt);
}
```
