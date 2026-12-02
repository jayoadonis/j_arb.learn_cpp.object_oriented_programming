#pragma once

#include <string_view>
#include <string>

namespace j_arb::learn_cpp::object_oriented_programming::
  polymorphism::example_i
{
  //REM: interface (can-do)
  class Identifiable
  {
    protected: explicit Identifiable() noexcept = default;
    protected: virtual ~Identifiable() = default;

    protected: Identifiable(
      Identifiable const&
    ) noexcept = default;
    protected: Identifiable(
      Identifiable &&
    ) noexcept = default;

    protected: Identifiable& operator=(
      Identifiable const&
    ) noexcept = default;
    protected: Identifiable& operator=(
      Identifiable &&
    ) noexcept = default;

    public: virtual void set_id(std::string in_id) = 0;
    public: virtual std::string_view get_id() const& noexcept = 0;
    public: virtual std::string get_id() && = 0;
    public: std::string get_id() const&& = delete;
  };
}