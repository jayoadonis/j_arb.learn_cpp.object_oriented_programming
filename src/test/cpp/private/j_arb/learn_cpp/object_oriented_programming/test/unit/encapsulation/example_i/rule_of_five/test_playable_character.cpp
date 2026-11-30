#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/encapsulation/example_i/rule_of_five/PlayableCharacter.h"

TEST_CASE("ENCAPSULATION EXAMPLE_I RULE_OF_FIVE TEST_PLAYABLE_CHARACTER", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::
    encapsulation::example_i::rule_of_five;

  SECTION("DEFAULT CTOR")
  {
    PlayableCharacter p1{};

    REQUIRE(p1.get_id().empty() == true);
    REQUIRE(p1.get_code_name().empty() == true);

    CHECK(p1.get_id() == "");
    CHECK(p1.get_code_name() == "");
  }

  SECTION("CUSTOM CTOR")
  {
    PlayableCharacter p1{"ID_123", "c0d3r"};

    REQUIRE(p1.get_id().empty() == false);
    REQUIRE(p1.get_code_name().empty() == false);

    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "c0d3r");
  }

  SECTION("SETTER")
  {
    PlayableCharacter p1{};

    p1.set_id("ID_123");

    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "");

    p1.set_code_name("c0d3r");

    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "c0d3r");

    p1.set_code_name("c0d3");

    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "c0d3");

    p1.set_code_name(p1.get_code_name());

    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "c0d3");

    p1.set_code_name(p1.get_code_name().substr(0,3));

    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "c0d");

    p1.set_code_name("l0ng_c0d3_n4m3");

    CHECK(p1.get_id() == "ID_123");
    CHECK(p1.get_code_name() == "l0ng_c0d3_n4m3");
  }

  SECTION("COPY CTOR")
  {
    PlayableCharacter p1{"ID_1", "cn_1"};

    PlayableCharacter p2{"ID_2", "cn_2"};

    CHECK(p1.get_id() == "ID_1");
    CHECK(p1.get_code_name() == "cn_1");
    CHECK(p2.get_id() == "ID_2");
    CHECK(p2.get_code_name() == "cn_2");

    p1 = p2;

    CHECK(p1.get_id() == "ID_2");
    CHECK(p1.get_code_name() == "cn_2");
    CHECK(p2.get_id() == "ID_2");
    CHECK(p2.get_code_name() == "cn_2");

    PlayableCharacter p3{p1};

    CHECK(p1.get_id() == "ID_2");
    CHECK(p1.get_code_name() == "cn_2");
    CHECK(p2.get_id() == "ID_2");
    CHECK(p2.get_code_name() == "cn_2");
    CHECK(p3.get_id() == "ID_2");
    CHECK(p3.get_code_name() == "cn_2");
  }
  
  SECTION("MOVE CTOR")
  {
    PlayableCharacter p1{"ID_1", "cn_1"};

    PlayableCharacter p2{"ID_2", "cn_2"};

    CHECK(p1.get_id() == "ID_1");
    CHECK(p1.get_code_name() == "cn_1");
    CHECK(p2.get_id() == "ID_2");
    CHECK(p2.get_code_name() == "cn_2");

    p1 = std::move(p2);

    CHECK(p1.get_id() == "ID_2");
    CHECK(p1.get_code_name() == "cn_2");
    CHECK(p2.get_id() == "");
    CHECK(p2.get_code_name() == "");

    PlayableCharacter const p3{std::move(p1)};

    CHECK(p1.get_id() == "");
    CHECK(p1.get_code_name() == "");
    CHECK(p2.get_id() == "");
    CHECK(p2.get_code_name() == "");
    CHECK(p3.get_id() == "ID_2");
    CHECK(p3.get_code_name() == "cn_2");

  }
}