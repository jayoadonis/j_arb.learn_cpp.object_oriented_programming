#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/abstraction/example_i/Identifiable.h"
#include "j_arb/learn_cpp/object_oriented_programming/abstraction/example_i/AbstractCharacter.h"
#include "j_arb/learn_cpp/object_oriented_programming/abstraction/example_i/PlayableCharacter.h"


TEST_CASE("ABSTRACTION EXAMPLE_I TEST_IDENTIFIABLE", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::
    abstraction::example_i;

  SECTION("STACK_POLYMORPHISM PRVALUE_EXTEND_LIFE")
  {
    Identifiable&& id0 = PlayableCharacter{"ID_0", "id0"};

    CHECK(id0.get_id() == "ID_0");

    PlayableCharacter* pc1 = dynamic_cast<PlayableCharacter*>(&id0);

    CHECK(pc1 != nullptr);
    CHECK(pc1->get_id() == "ID_0");
    CHECK(pc1->get_code_name() == "id0");

    Identifiable&& id1 = static_cast<PlayableCharacter&&>(*pc1);

    CHECK(id1.get_id() == "ID_0");

    CHECK(pc1 != nullptr);
    CHECK(pc1->get_id() == "ID_0");
    CHECK(pc1->get_code_name() == "id0");

    PlayableCharacter* pc2 = dynamic_cast<PlayableCharacter*>(&id1);

    CHECK(pc2 != nullptr);
    CHECK(pc2->get_id() == "ID_0");
    CHECK(pc2->get_code_name() == "id0");
  }
}