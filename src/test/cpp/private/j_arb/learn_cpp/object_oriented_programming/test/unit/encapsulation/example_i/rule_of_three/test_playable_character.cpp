#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include "j_arb/learn_cpp/object_oriented_programming/encapsulation/example_i/rule_of_three/PlayableCharacter.h"

TEST_CASE("ENCAPSULATION EXAMPLE_I RULE_OF_THREE TEST_PLAYABLE_CHARACTER", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::
    encapsulation::example_i::rule_of_three;

  SECTION("DEFAULT CTOR")
  {
    PlayableCharacter p1{};

    REQUIRE(p1.get_id().empty() == true);
    REQUIRE(p1.get_code_name().empty() == true);
  }

  SECTION("CUSTOM CTOR")
  {
    PlayableCharacter p1{"ID_123"};

    REQUIRE(p1.get_id().empty() == false);
    REQUIRE(p1.get_code_name().empty() == true);
    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "");

    PlayableCharacter p2{"ID_321", "c0d3r"};

    REQUIRE(p2.get_id().empty() == false);
    REQUIRE(p2.get_code_name().empty() == false);
    CHECK(p2.get_id() == "ID_321");
    CHECK(p2.get_code_name() == "c0d3r");
  }

  SECTION("SETTER")
  {
    PlayableCharacter p1{};

    p1.set_id("ID_123");

    CHECK(p1.get_id() == "ID_123");

    p1.set_id("ID_0");

    CHECK(p1.get_id() == "ID_0");

    p1.set_id(nullptr);

    CHECK(p1.get_id().empty() == true);

    p1.set_code_name("c0d3r");

    CHECK(p1.get_code_name() == "c0d3r");

    p1.set_code_name("c0d3");

    CHECK(p1.get_code_name() == "c0d3");

    p1.set_code_name(nullptr);

    CHECK(p1.get_code_name() == "");
  }
}