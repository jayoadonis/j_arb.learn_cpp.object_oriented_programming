#pragma once

#include <ostream>

namespace j_arb::learn_cpp::object_oriented_programming::
  abstraction::example_i
{
  enum class EHealthEffect : unsigned int
  {
    NONE = 0,
    MENTAL = 1u << 0,
    PHYSICAL = 1u << 1,
    DEBUFF = 1u << 2,

    _END = 1u << 31
  };

  inline char const* get_type_as_cstr(EHealthEffect in_health_effect) noexcept
  {
    switch (in_health_effect)
    {
    case EHealthEffect::_END: return "_END";
    case EHealthEffect::DEBUFF: return "DEBUFF";
    case EHealthEffect::PHYSICAL: return "PHYSICAL";
    case EHealthEffect::MENTAL: return "MENTAL";
    case EHealthEffect::NONE: return "NONE";
    }

    return "UNION";
  }

  inline std::ostream& operator<<(std::ostream& os, EHealthEffect rhs)
  {
    return os << get_type_as_cstr(rhs) 
      << "~" << static_cast<unsigned int>(rhs);
  }

  inline EHealthEffect operator|(
    EHealthEffect rhs, EHealthEffect lhs)
  {
    return static_cast<EHealthEffect>(
      static_cast<unsigned int>(rhs) |
        static_cast<unsigned int>(lhs)
    );
  }
}