#pragma once

#include "./Character.h"

namespace j_arb::learn_cpp::object_oriented_programming::
  polymorphism::example_i
{
  //REM: (is-a) concrete
  class NonPlayableCharacter : public Character
  {
    using Character::Character;
    public: explicit NonPlayableCharacter(
      std::string in_id
    ) : Character(
          in_id, 
          std::string{NonPlayableCharacter::PREFIX}
        )
    {
    }
    public: void set_code_name(
      std::string in_code_name
    ) override 
    {
      if(in_code_name.empty())
      {
        this->Character::set_code_name(
          std::string{NonPlayableCharacter::PREFIX}
        );
        return;
      }

      std::string result{};
      result.reserve(
        NonPlayableCharacter::PREFIX.size() + 1 + in_code_name.size()
      );
      result.append(NonPlayableCharacter::PREFIX);
      result.push_back('-');
      result.append(in_code_name);

      this->Character::set_code_name(
        std::move(result)
      );
    }
    public: static constexpr std::string_view PREFIX = "npc";
  };
}