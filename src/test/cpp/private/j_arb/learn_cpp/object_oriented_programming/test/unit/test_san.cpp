#include <catch2/catch_test_macros.hpp>

#include <iomanip>
#include <iostream>

TEST_CASE("TEST SANITIZER", "[.unit]")
{
  //REM: UBSan: if available and do flag `-ftrivial-auto-var-init=pattern`
  bool flag; // Uninitialized: holds random stack garbage
  if (flag) { // UBSan catches this: load of value which is not a valid bool
    // std::cout << ">>>> " << std::boolalpha << flag << "\n"; 
  }

  //REM: UBSan: 
  int max_val = INT_MAX;
  int overflow = max_val + 1; //REM: Signed integer overflow
  (void)overflow;

  //REM: UBSan/ASan:
  int arr[3] = { 10, 20, 30 };
  int val = arr[5]; //REM: Buffer overflow
  (void)val;

  //REM: ASan: 
  int* ptr = new int{101};
  delete ptr; 
  // ptr = nullptr;
  int x = *ptr; //REM: use-after-free (deref)
}