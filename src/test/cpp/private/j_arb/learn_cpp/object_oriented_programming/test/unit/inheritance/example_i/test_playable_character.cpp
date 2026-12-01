#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/inheritance/example_i/PlayableCharacter.h"

TEST_CASE("INHERITANCE EXAMPLE_I TEST_PLAYABLE_CHARACTER", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::
    inheritance::example_i;

  SECTION("DEFAULT_CTOR")
  {
    PlayableCharacter pc1{};

    REQUIRE(pc1.get_id().empty() == true);
    REQUIRE(pc1.get_code_name().empty() == true);
  }

  SECTION("CUSTOM_CTOR")
  {
    PlayableCharacter pc1{"ID_123", "c0d3r"};

    REQUIRE(pc1.get_id().empty() == false);
    REQUIRE(pc1.get_code_name().empty() == false);

    CHECK(pc1.get_id() == "ID_123");
    CHECK(pc1.get_code_name() == "c0d3r");
  }

  SECTION("SETTER")
  {
    PlayableCharacter pc1{};

    pc1.set_id("ID_123");

    CHECK(pc1.get_id() == "ID_123");
    CHECK(pc1.get_code_name() == "");
  
    pc1.set_code_name("c0d3rOZ");

    CHECK(pc1.get_id() == "ID_123");
    CHECK(pc1.get_code_name() == "c0d3rOZ");
  }

  SECTION("COPY_CTOR")
  {
    PlayableCharacter pc1{"ID_123", "c0d3r"};
    PlayableCharacter pc2{pc1};

    CHECK(pc1.get_id() == "ID_123");
    CHECK(pc1.get_code_name() == "c0d3r");
    
    CHECK(pc2.get_id() == "ID_123");
    CHECK(pc2.get_code_name() == "c0d3r");
  }

  SECTION("MOVE_CTOR")
  {
    PlayableCharacter pc1{"ID_123", "c0d3r"};
    PlayableCharacter pc2 = std::move(pc1);

    CHECK(pc1.get_id() == "");
    CHECK(pc1.get_code_name() == "");
    
    CHECK(pc2.get_id() == "ID_123");
    CHECK(pc2.get_code_name() == "c0d3r");
  }

  SECTION("COPY_ASSIGN_OP")
  {
    PlayableCharacter pc1{"ID_123", "c0d3r"};
    PlayableCharacter pc2{};

    pc2 = pc1;
    
    CHECK(pc1.get_id() == "ID_123");
    CHECK(pc1.get_code_name() == "c0d3r");
    
    CHECK(pc2.get_id() == "ID_123");
    CHECK(pc2.get_code_name() == "c0d3r");
  }

  SECTION("MOVE_ASSIGN_OP")
  {
    PlayableCharacter pc1{"ID_123", "c0d3r"};
    PlayableCharacter pc2{};

    pc2 = std::move(pc1);
    
    CHECK(pc1.get_id() == "");
    CHECK(pc1.get_code_name() == "");
    
    CHECK(pc2.get_id() == "ID_123");
    CHECK(pc2.get_code_name() == "c0d3r");
  }
}