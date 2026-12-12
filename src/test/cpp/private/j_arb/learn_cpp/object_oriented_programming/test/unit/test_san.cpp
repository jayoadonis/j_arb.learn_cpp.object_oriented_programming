#include <catch2/catch_test_macros.hpp>


TEST_CASE("TEST SANITIZER", "[.unit]")
{
  bool flag; // Uninitialized: holds random stack garbage
  if (flag) { // UBSan catches this: load of value which is not a valid bool
    //...
  }

  int max_val = INT_MAX;
  int overflow = max_val + 1;
  (void)overflow;

  int arr[3] = { 10, 20, 30 };
  int val = arr[5];
  (void)val;
}