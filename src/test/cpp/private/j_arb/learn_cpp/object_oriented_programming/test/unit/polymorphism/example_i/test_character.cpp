#include <catch2/catch_test_macros.hpp>

#include <vector>
#include <iostream>

#include "j_arb/learn_cpp/object_oriented_programming/polymorphism/example_i/Character.h"
#include "j_arb/learn_cpp/object_oriented_programming/polymorphism/example_i/PlayableCharacter.h"
#include "j_arb/learn_cpp/object_oriented_programming/polymorphism/example_i/NonPlayableCharacter.h"

TEST_CASE("POLYMORPHISM EXAMPLE_I TEST_CHARACTER", "[unit]")
{
  using namespace j_arb::learn_cpp::object_oriented_programming::
    polymorphism::example_i;

  SECTION("DIRECT_INITIALIZATION_COVERT_CTOR")
  {
    Character c0{"ID_0", "c0"};

    PlayableCharacter pc1{"ID_1", "c1"};

    NonPlayableCharacter npc3{"ID_2", "c2"};

    CHECK(c0.get_id() == "ID_0");
    CHECK(c0.get_code_name() == "c0");

    CHECK(pc1.get_id() == "ID_1");
    CHECK(pc1.get_code_name() == "c1");
    
    CHECK(npc3.get_id() == "ID_2");
    CHECK(npc3.get_code_name() == "c2");
  }

  SECTION("INDIRECT_INTIALIZATION_COPY_THEN_MOVE PRIOR_CXX17, otherwise RVO")
  {
    Character c0 = Character{"ID_0", "c0"};

    PlayableCharacter pc1 
      = PlayableCharacter{"ID_1", "c1"};

    NonPlayableCharacter npc2 
      = NonPlayableCharacter{"ID_2", "c2"}; 

    CHECK(c0.get_id() == "ID_0");
    CHECK(c0.get_code_name() == "c0");

    CHECK(pc1.get_id() == "ID_1");
    CHECK(pc1.get_code_name() == "c1");

    CHECK(npc2.get_id() == "ID_2");
    CHECK(npc2.get_code_name() == "c2");
  }

  SECTION("STACK_POLYMORPHISM")
  {
    PlayableCharacter pc1{"ID_1", "pc1"};
    NonPlayableCharacter npc2{"ID_2"};

    Character c0{"ID_0", "c0"};
    Character c1 = pc1;
    Character c2 = npc2;

    CHECK(pc1.get_id() == c1.get_id());
    CHECK(pc1.get_code_name() == c1.get_code_name());

    CHECK(npc2.get_id() == c2.get_id());
    CHECK(npc2.get_code_name() == c2.get_code_name());

    Character c{"ID_0", "c0"};
    PlayableCharacter pc{"ID_1", "p1"};
    NonPlayableCharacter npc{"ID_2"};

    std::vector<Character*> non_owning_c_list = {
      &c, &pc, &npc
    };

    for(Character* _c : non_owning_c_list)
    {
      CHECK(_c->get_id().empty() == false);
      CHECK(_c->get_code_name().empty() == false);

      if(PlayableCharacter* _pc 
          = dynamic_cast<PlayableCharacter*>(_c))
      {
        CHECK(_pc->get_id() == "ID_1");
        CHECK(_pc->get_code_name() == "p1");
      }
      else if(NonPlayableCharacter* _npc 
          = dynamic_cast<NonPlayableCharacter*>(_c))
      {
        CHECK(_npc->get_id() == "ID_2");
        CHECK(_npc->get_code_name() == "npc");
      }
      else
      {
        CHECK(_c->get_id() == "ID_0");
        CHECK(_c->get_code_name() == "c0");
      }
    }

  }

  SECTION("HEAP_POLYMORPHISM")
  {
    std::vector<Character*> owning_c_list = {
      new Character{"ID_0", "c0"},
      new PlayableCharacter{"ID_1", "p1"},
      new NonPlayableCharacter{"ID_2"}
    };
    
    for(Character* c : owning_c_list)
    {
      CHECK(c->get_id().empty() == false);
      CHECK(c->get_code_name().empty() == false);

      if(PlayableCharacter* pc 
          = dynamic_cast<PlayableCharacter*>(c))
      {
        CHECK(pc->get_id() == "ID_1");
        CHECK(pc->get_code_name() == "p1");
      }
      else if(NonPlayableCharacter* npc 
          = dynamic_cast<NonPlayableCharacter*>(c))
      {
        CHECK(npc->get_id() == "ID_2");
        CHECK(npc->get_code_name() == "npc");
      }
      else
      {
        CHECK(c->get_id() == "ID_0");
        CHECK(c->get_code_name() == "c0");
      }
    }

    for(Character* c : owning_c_list) 
    {
      delete c;
    }
  }

  SECTION("STACK_POLYMORPHISM PRVALUE_EXTEND_LIFE")
  {
    Character&& c0 = Character{"ID_0", "c0"};
    CHECK(c0.get_id() == "ID_0");

    Character&& c1 = PlayableCharacter{"ID_1", "c1"};
    CHECK(c1.get_id() == "ID_1");

    Character&& c2 = NonPlayableCharacter{"ID_2"};
    CHECK(c2.get_id() == "ID_2");
  }
}