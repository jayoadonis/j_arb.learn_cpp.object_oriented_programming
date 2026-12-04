#pragma once

#include <string>
#include <string_view>

#include "j_arb/learn_cpp/object_oriented_programming/export.h"

namespace j_arb::learn_cpp::object_oriented_programming::
  abstraction::example_i
{
  class Identifiable
  {
    protected: OBJECT_ORIENTED_PROGRAMMING_API
      explicit Identifiable() noexcept;
    public: virtual OBJECT_ORIENTED_PROGRAMMING_API 
      ~Identifiable();

    protected: OBJECT_ORIENTED_PROGRAMMING_API
      Identifiable(Identifiable const&) noexcept;

    protected: OBJECT_ORIENTED_PROGRAMMING_API
      Identifiable(Identifiable&&) noexcept;

    protected: OBJECT_ORIENTED_PROGRAMMING_API
      Identifiable& operator=(
        Identifiable const&) noexcept;

    protected: OBJECT_ORIENTED_PROGRAMMING_API
      Identifiable& operator=(
        Identifiable&&) noexcept;

    public: virtual void set_id(std::string id) = 0;

    public: virtual std::string_view get_id() const& noexcept = 0;

    public: std::string get_id() const&& = delete;

    public: virtual std::string get_id() && = 0;

  };
}

#if defined(OBJECT_ORIENTED_PROGRAMMING_BUILD_HHO)
# include "j_arb/learn_cpp/object_oriented_programming/abstraction/example_i/Identifiable.cpp"
#endif