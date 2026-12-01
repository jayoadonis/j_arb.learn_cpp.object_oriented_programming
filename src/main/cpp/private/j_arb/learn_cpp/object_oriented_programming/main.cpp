
#include <cstdio>
#include <iostream>
#include <string_view>
#include "j_arb/learn_cpp/object_oriented_programming/App.h"

int main(int arg_c, char** arg_v) {

  using namespace j_arb::learn_cpp;

  object_oriented_programming::App app;

  std::string title("OOP");

  app.set_title(title);

  std::fprintf(stdout, "::: %s\n", app.get_title().c_str());

  app.set_title("OOP_II");

  std::fprintf(stdout, "::: %s\n", app.get_title().c_str());

  std::fprintf(stdout, "::: %s\n", "Hi there!");

  int max_val = std::numeric_limits<int>::max();
  //REM: BUG UBSan (signed-integer-overflow)
  int overflowed = max_val + 1;
  (void)overflowed;
  std::cout << "[X] Survived!!! signed-integer-overflow! Value: " << overflowed << "\n";

  int arr[3] = {10, 20, 30};
  int idx = 3; //REM: Valid indices are 0, 1, 2
  //REM: BUG UBSan (index 3 out of bounds for type 'int [3]')
  //REM: BUG ASan (Stack-buffer-overflow)
  int oob_val = arr[idx];
  (void)oob_val;
  std::cout << "[X] Survived!!! Index-Out-of-Bounds/Stack-Buffer-Overflow Array Access! Value: " << oob_val << "\n";

  int val = 1;
  int shift_amount = 32; //REM: Must be 0..31 for a 32-bit int
  //REM: BUG UBSan (shift exponent 32 is too large for 32-bit type 'int')
  int shifted = val << shift_amount;
  (void)shifted;
  std::cout << "[X] Survived!!! Invalid Bitwise Shift! Value: " << shifted << "\n";

  {
    int (*get_value)(bool) = [](bool condition) -> int {
      if (condition) {
        return 42;
      }
      //REM: BUG UBSan (execution reached the end of a value-returning function without returning a value)
    };

    int v = get_value(false);
    (void)v;
    std::cout << "[X] Survived!!! Missing Return Statement in a Non-Void Function! Value: " << v << "\n";
  }

  int* ptr = new int(42);
  delete ptr;
  //REM: BUG ASan: Reading memory that has already been freed
  int leaked_val = *ptr; 
  std::cout << "[X] Survived!!! heap-use-after-free! Value: " << leaked_val << "\n";

  int* arr2 = new int[4];
  arr2[0] = 10;
  //REM: BUG ASan: Out-of-bounds write (index 4 is past the 4-element array)
  arr2[4] = 99;
  delete[] arr2;
  std::cout << "[X] Survived!!! buffer-overflow!" << "\n";
  
  int* null_ptr = nullptr;
  //REM: BUG ASan: Fatal OS access violation (unrecoverable even with halt_on_error=0)
  *null_ptr = 123;
  std::cout << "[X] Survived!!! access-violation!" << "\n";

  object_oriented_programming::func_app(arg_c, arg_v);


  return 0;
}