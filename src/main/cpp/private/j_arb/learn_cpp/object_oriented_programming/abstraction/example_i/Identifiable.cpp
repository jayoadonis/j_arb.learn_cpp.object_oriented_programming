
#include "j_arb/learn_cpp/object_oriented_programming/abstraction/example_i/Identifiable.h"

namespace j_arb::learn_cpp::object_oriented_programming::
  abstraction::example_i
{
  OBJECT_ORIENTED_PROGRAMMING_API_INLINE
    Identifiable::Identifiable() noexcept = default;

  OBJECT_ORIENTED_PROGRAMMING_API_INLINE
    Identifiable::~Identifiable() = default;

  OBJECT_ORIENTED_PROGRAMMING_API_INLINE
    Identifiable::Identifiable(
      Identifiable const&
    ) noexcept = default;

  OBJECT_ORIENTED_PROGRAMMING_API_INLINE
    Identifiable::Identifiable(
      Identifiable &&
    ) noexcept = default;

  OBJECT_ORIENTED_PROGRAMMING_API_INLINE
    Identifiable& Identifiable::operator=(
      Identifiable const&
    ) noexcept = default;

  OBJECT_ORIENTED_PROGRAMMING_API_INLINE
    Identifiable& Identifiable::operator=(
      Identifiable &&
    ) noexcept = default;
}