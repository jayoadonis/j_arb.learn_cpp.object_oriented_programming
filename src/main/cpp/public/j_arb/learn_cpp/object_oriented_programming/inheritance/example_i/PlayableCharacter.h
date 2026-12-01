#pragma once

#include "./Character.h"

namespace j_arb::learn_cpp::object_oriented_programming::
  inheritance::example_i
{
  class PlayableCharacter : public Character 
  {
    public: using Character::Character;
  };
}