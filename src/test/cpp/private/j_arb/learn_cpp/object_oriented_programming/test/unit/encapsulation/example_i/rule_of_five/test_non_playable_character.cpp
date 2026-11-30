#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/encapsulation/example_i/rule_of_five/NonPlayableCharacter.h"

TEST_CASE("ENCAPSULATION EXAMPLE_I RULE_OF_FIVE TEST_NON_PLAYABLE_CHARACTER", "[unit]")
{

  using namespace j_arb::learn_cpp::object_oriented_programming::
    encapsulation::example_i::rule_of_five;

  SECTION("DEFAULT CTOR")
  {
    NonPlayableCharacter npc1{};

    REQUIRE(npc1.get_id().empty() == true);
    REQUIRE(npc1.get_code_name().empty() == true);
  }

  SECTION("CUSTOM CTOR")
  {
    NonPlayableCharacter npc1{"ID_123", "c0d3r"};

    REQUIRE(npc1.get_id().empty() == false);
    REQUIRE(npc1.get_code_name().empty() == false);

    CHECK(npc1.get_id() == "ID_123");
    CHECK(npc1.get_code_name() == "c0d3r");
  }

  SECTION("SETTER")
  {
    NonPlayableCharacter npc1{"ID_123", "c0d3r"};

    CHECK(npc1.get_id() == "ID_123");
    CHECK(npc1.get_code_name() == "c0d3r");
  
    npc1.set_id("ID_1");

    CHECK(npc1.get_id() == "ID_1");
    CHECK(npc1.get_code_name() == "c0d3r");

    npc1.set_code_name("c0d3");

    CHECK(npc1.get_id() == "ID_1");
    CHECK(npc1.get_code_name() == "c0d3");
  }
}