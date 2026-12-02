#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/polymorphism/example_i/NonPlayableCharacter.h"

TEST_CASE("POLYMORPHISM EXAMPLE_I TEST_NON_PLAYABLE_CHARACTER", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::
    polymorphism::example_i;

  SECTION("CUSTOM_CTOR")
  {
    NonPlayableCharacter npc1{"ID_123"};

    CHECK(npc1.get_id() == "ID_123");
    CHECK(npc1.get_code_name() == "npc");

    npc1.set_code_name("c0d3r");

    CHECK(npc1.get_id() == "ID_123");
    CHECK(npc1.get_code_name() == "npc-c0d3r");
  }
}