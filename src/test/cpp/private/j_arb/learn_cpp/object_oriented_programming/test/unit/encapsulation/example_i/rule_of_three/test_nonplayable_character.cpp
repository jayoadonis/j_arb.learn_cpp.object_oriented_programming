#include <catch2/catch_test_macros.hpp>

#include <iostream>
#include "j_arb/learn_cpp/object_oriented_programming/encapsulation/example_i/rule_of_three/NonPlayableCharacter.h"

TEST_CASE("ENCAPSULATION EXAMPLE_I RULE_OF_THREE TEST_NON_PLAYABLE_CHARACTER", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::
    encapsulation::example_i::rule_of_three;

  SECTION("DEFAULT CTOR")
  {
    NonPlayableCharacter npc1{};

    REQUIRE(npc1.get_id().empty() == true);
    REQUIRE(npc1.get_code_name().empty() == true);

    CHECK(npc1.get_id() == "");
    CHECK(npc1.get_code_name() == "");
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
    NonPlayableCharacter npc1{};

    npc1.set_id("ID_123");

    CHECK(npc1.get_id() == "ID_123");
    CHECK(npc1.get_code_name() == "");

    npc1.set_code_name("c0d3r");
    std::string_view v1 = npc1.get_code_name();

    CHECK(npc1.get_id() == "ID_123");
    CHECK(npc1.get_code_name() == "c0d3r");

    npc1.set_code_name("s_n");
    std::string_view v2 = npc1.get_code_name();

    CHECK(npc1.get_id() == "ID_123");
    CHECK(npc1.get_code_name() == "s_n");

    CHECK(v1.data() == v2.data());

    npc1.set_code_name("new_long_name");
    // std::string_view v3 = npc1.get_code_name();

    // CHECK(v2.data() == v3.data());

    // std::cout << ">>>> " << v2 << "\n";

  }
}