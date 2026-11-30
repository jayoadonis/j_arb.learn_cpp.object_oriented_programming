#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/encapsulation/example_i/rule_of_zero/NonPlayableCharacter.h"

TEST_CASE("ENCAPSULATION EXAMPLE_I RULE_OF_ZERO TEST_NON_PLAYABLE_CHARACTER", "[unit]")
{

  using namespace j_arb::learn_cpp::object_oriented_programming::
    encapsulation::example_i::rule_of_zero;

  SECTION("DEFAULT CTOR")
  {
    NonPlayableCharacter npc1{};

    REQUIRE(npc1.get_id().empty() == true);
    REQUIRE(npc1.get_code_name().empty() == true);

    npc1.set_id("ID_123");

    CHECK(npc1.get_id().empty() == false);
    CHECK(npc1.get_id() == "ID_123");

    npc1.set_id(nullptr);

    CHECK(npc1.get_id().empty() == true);
  }
}