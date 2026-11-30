
#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include "j_arb/learn_cpp/object_oriented_programming/encapsulation/example_i/rule_of_zero/PlayableCharacter.h"


TEST_CASE(
  "ENCAPSULATION EXAMPLE_I RULE_OF_ZERO TEST_PLAYABLE_CHARACTER",
  "[unit]"
) {

  using namespace j_arb::learn_cpp::object_oriented_programming::
    encapsulation::example_i::rule_of_zero;

  SECTION("DEFAULT CTOR")
  {
    PlayableCharacter p1{};

    REQUIRE(p1.get_id().empty() == true);
    REQUIRE(p1.get_code_name().empty() == true);
    CHECK(p1.get_id() == "");
    CHECK(p1.get_code_name() == "");

    p1.set_id("ID_123");

    REQUIRE(p1.get_id().empty() == false);
    REQUIRE(p1.get_code_name().empty() == true);
    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "");

    p1.set_code_name("c0d3r");
    
    REQUIRE(p1.get_id().empty() == false);
    REQUIRE(p1.get_code_name().empty() == false);
    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "c0d3r");
  }

  SECTION("CUSTOM CTOR")
  {
    PlayableCharacter p1{"", ""};

    REQUIRE(p1.get_id().empty() == true);
    REQUIRE(p1.get_code_name().empty() == true);
    
    PlayableCharacter p2{"ID_123", "c0d3r"};

    REQUIRE(p2.get_id().empty() == false);
    REQUIRE(p2.get_code_name().empty() == false);
    CHECK(p2.get_id() == "ID_123");
    CHECK(p2.get_code_name() == "c0d3r");
  }

  //REM: Deleted, because we have a mem-attr std::unique_ptr
  // SECTION("COPYING")
  // {
  //   PlayableCharacter p1{"ID_123", "c0d3r"};

  //   PlayableCharacter p2{"ID_321", "hu5tl3r"};

  //   CHECK(p1.get_id() == "ID_123");
  //   CHECK(p1.get_code_name() == "c0d3r");
  //   CHECK(p2.get_id() == "ID_321");
  //   CHECK(p2.get_code_name() == "hu5tl3r");

  //   p1 = p2;

  //   CHECK(p1.get_id() == "ID_321");
  //   CHECK(p1.get_code_name() == "hu5tl3r");
  // }

  SECTION("MOVING")
  {
    PlayableCharacter p1{"ID_123",""};

    REQUIRE(p1.get_id().empty() == false);

    std::string x = std::move(p1).get_id();

    REQUIRE(p1.get_id().empty() == true);
    CHECK(x == "ID_123");
    
    PlayableCharacter p3{"ID_000","zero"};

    PlayableCharacter p4{"ID_111", "one"};

    CHECK(p3.get_id() == "ID_000");
    CHECK(p3.get_code_name() == "zero");
    CHECK(p4.get_id() == "ID_111");
    CHECK(p4.get_code_name() == "one");

    p3 = std::move(p4);

    REQUIRE(p4.get_id().empty() == true);
    REQUIRE(p4.get_code_name().empty() == true);
    CHECK(p3.get_id() == "ID_111");
    CHECK(p3.get_code_name() == "one");
  }
}