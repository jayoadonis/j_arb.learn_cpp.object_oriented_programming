
#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/polymorphism/example_i/PlayableCharacter.h"

TEST_CASE("POLYMORPHISM EXAMPLE_I TEST_PLAYABLE_CHARACTER", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::
    polymorphism::example_i;

  SECTION("CUSTOM_CTOR")
  {
    PlayableCharacter pc1{"ID_123", "c0d3r"};

    CHECK(pc1.get_id() == "ID_123");
    CHECK(pc1.get_code_name() == "c0d3r");

    pc1.set_id("ID_321");

    CHECK(pc1.get_id() == "ID_321");
    CHECK(pc1.get_code_name() == "c0d3r");

    pc1.set_code_name("coder");

    CHECK(pc1.get_id() == "ID_321");
    CHECK(pc1.get_code_name() == "coder");
    
  }
}