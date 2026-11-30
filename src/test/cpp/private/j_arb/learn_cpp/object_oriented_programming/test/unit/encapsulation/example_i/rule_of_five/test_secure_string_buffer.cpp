#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/encapsulation/example_i/rule_of_five/SecureStringBuffer.h"


TEST_CASE("ENCAPSULATION EXAMPLE_I RULE_OF_FIVE TEST_SECURE_STRING_BUFFER", "[unit]")
{

  using namespace j_arb::learn_cpp::object_oriented_programming::
    encapsulation::example_i::rule_of_five;

  SECTION("DEFAULT CTOR")
  {
    SecureStringBuffer ssb1{};

    REQUIRE(ssb1.view().empty() == true);
  }

  SECTION("SETTER")
  {
    SecureStringBuffer ssb1{};

    ssb1.assign("ID_123");

    REQUIRE(ssb1.view().empty() == false);
    CHECK(ssb1.view() == "ID_123");

    std::string id_copy{ssb1.view()};

    CHECK(ssb1.view() == "ID_123");
    CHECK(id_copy == "ID_123");

    std::string id_move = std::move(ssb1).extract();

    CHECK(ssb1.view() == "");
    CHECK(id_move == "ID_123");
  }
}