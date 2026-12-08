
#include <catch2/catch_test_macros.hpp>

#include "j_arb/learn_cpp/object_oriented_programming/abstraction/example_i/AbstractCharacter.h"
#include "j_arb/learn_cpp/object_oriented_programming/abstraction/example_i/PlayableCharacter.h"


TEST_CASE("ABSTRACTION EXAMPLE_I TEST_ABSTRACT_CHARACTER", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::
    abstraction::example_i;

  SECTION("STACK_POLYMORPHISM PRVALUE_LIFE_EXTEND")
  {
    AbstractCharacter&& pc1 = PlayableCharacter{"ID_1", "pc1"};
    
    CHECK(pc1.get_id() == "ID_1");
    CHECK(pc1.get_code_name() == "pc1");
    CHECK(pc1.get_health_effect() == EHealthEffect::NONE);

    pc1.set_health_effect(EHealthEffect::PHYSICAL);

    CHECK(pc1.get_health_effect() == EHealthEffect::PHYSICAL);

    pc1.set_health_effect(
      EHealthEffect::MENTAL | EHealthEffect::DEBUFF
    );

    CHECK(pc1.get_health_effect() == 
      (EHealthEffect::DEBUFF | EHealthEffect::MENTAL));
  }

  SECTION("HEAP_POLYMORPHISM")
  {
    AbstractCharacter* pc1 = new PlayableCharacter{"ID_1", "pc1"};
    
    CHECK(pc1->get_id() == "ID_1");
    CHECK(pc1->get_code_name() == "pc1");

    delete pc1;
  }
}