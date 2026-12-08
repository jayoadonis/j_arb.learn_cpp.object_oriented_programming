#pragma once

#include <string_view>
#include <string>

#include "./Identifiable.h"
#include "./EHealthEffect.h"

namespace j_arb::learn_cpp::object_oriented_programming::abstraction::example_i
{
  //REM: (is-a) abstract-class
  class AbstractCharacter : public Identifiable
  {
    public: explicit AbstractCharacter(
      std::string id, std::string code_name
    ) : m_id(std::move(id)), 
        m_code_name(std::move(code_name)),
        m_health_effect(EHealthEffect::NONE)
    {
    }

    public: OBJECT_ORIENTED_PROGRAMMING_API
      ~AbstractCharacter() override = 0;

    protected: AbstractCharacter(
      AbstractCharacter const&) = default;

    protected: AbstractCharacter(
      AbstractCharacter&&) noexcept = default;

    protected: AbstractCharacter& operator=(
      AbstractCharacter const&) = default;

    protected: AbstractCharacter& operator=(
      AbstractCharacter&&) noexcept = default;

    public: void set_id(std::string id) override
    {
      this->m_id = std::move(id);
    }

    public: std::string_view get_id() const& noexcept override
    {
      return this->m_id;
    }

    public: std::string get_id() && override
    {
      return std::move(this->m_id);
    }

    public: virtual void set_code_name(std::string code_name)
    {
      this->m_code_name = std::move(code_name);
    }

    public: virtual std::string_view get_code_name() const& noexcept
    {
      return this->m_code_name;
    }

    public: virtual std::string get_code_name() &&
    {
      return std::move(this->m_code_name);
    }

    public: std::string get_code_name() const&& = delete;

    public: virtual void set_health_effect(EHealthEffect in_health_effect)
    {
      this->m_health_effect = in_health_effect;
    }

    public: virtual EHealthEffect get_health_effect() const& noexcept
    {
      return this->m_health_effect;
    }

    protected: std::string m_id;
    protected: std::string m_code_name;
    protected: EHealthEffect m_health_effect;
  };

  // inline AbstractCharacter::~AbstractCharacter() = default;

#if defined(OBJECT_ORIENTED_PROGRAMMING_BUILD_HHO)
# include "j_arb/learn_cpp/object_oriented_programming/abstractions/example_i/AbstractCharacter.cpp"
#endif
}