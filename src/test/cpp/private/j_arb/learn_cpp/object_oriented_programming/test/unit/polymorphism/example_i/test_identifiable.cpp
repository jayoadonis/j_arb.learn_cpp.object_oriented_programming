#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/polymorphism/example_i/Identifiable.h"
#include "j_arb/learn_cpp/object_oriented_programming/polymorphism/example_i/PlayableCharacter.h"
#include "j_arb/learn_cpp/object_oriented_programming/polymorphism/example_i/NonPlayableCharacter.h"

TEST_CASE("POLYMORPHISM EXAMPLE_I TEST_IDENTIFIABLE", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::polymorphism::example_i;

  SECTION("HEAP_POLYMORPHISM DYNAMIC_DISPATCH")
  {
    Identifiable* id0 
      = new Character{"ID_0", "c0"};

    Identifiable* id1 
      = new PlayableCharacter{"ID_1", "c1"};

    Identifiable* id2 
      = new NonPlayableCharacter{"ID_2", "c2"};

    CHECK(id0->get_id() == "ID_0");
    CHECK(id1->get_id() == "ID_1");
    CHECK(id2->get_id() == "ID_2");

    Character const* c0 
      = dynamic_cast<Character const*>(id0);
    CHECK(c0->get_code_name() == "c0");

    Character const* c1 
      = dynamic_cast<Character const*>(id1);
    CHECK(c1->get_code_name() == "c1");

    Character const* c2 
      = dynamic_cast<Character const*>(id2);
    CHECK(c2->get_code_name() == "c2");

    delete id2;
    delete id1;
    delete id0;
  }
  
  SECTION("STACK_POLYMORPHISM PRVALUE_EXTEND_LIFE")
  {
    Identifiable&& c0 = Character{"ID_0", "c0"};
    CHECK(c0.get_id() == "ID_0");

    Identifiable&& c1 = PlayableCharacter{"ID_1", "c1"};
    CHECK(c1.get_id() == "ID_1");

    Identifiable&& c2 = NonPlayableCharacter{"ID_2"};
    CHECK(c2.get_id() == "ID_2");
  }
}