#pragma once

#include "./AbstractCharacter.h"

namespace j_arb::learn_cpp::object_oriented_programming::
  abstraction::example_i
{
  class PlayableCharacter : public AbstractCharacter
  {
    public: using AbstractCharacter::AbstractCharacter;
    
    // public: explicit PlayableCharacter(std::string id, std::string cn) : AbstractCharacter(std::move(id), std::move(cn)) {}
  };
}