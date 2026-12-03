#pragma once

#include "./Character.h"

namespace j_arb::learn_cpp::object_oriented_programming::
  polymorphism::example_i
{
  //REM: (is-a) concrete
  class PlayableCharacter : public Character
  {
    public: using Character::Character;
  };
}