#pragma once

#include "./Identifiable.h"

namespace j_arb::learn_cpp::object_oriented_programming::
  polymorphism::example_i
{
  //REM: concrete
  class Character : public virtual Identifiable
  {
    // public: explicit Character() noexcept : Identifiable()
    // {
    // }
    public: explicit Character(
      std::string in_id,
      std::string in_code_name
    ) : Identifiable(),
        m_id(std::move(in_id)),
        m_code_name(std::move(in_code_name))
    { 
    }

    public: void set_id(std::string in_id) override
    {
      this->m_id = std::move(in_id);
    }
    public: std::string_view get_id() const& noexcept override
    {
      return this->m_id;
    }
    public: std::string get_id() && override
    {
      return std::move(this->m_id);
    }
    public: virtual void set_code_name(std::string in_code_name)
    {
      this->m_code_name = std::move(in_code_name);
    }
    public: virtual std::string_view get_code_name() const& noexcept
    {
      return this->m_code_name;
    }
    public: virtual std::string get_code_name() &&
    {
      return std::move(this->m_code_name);
    }
    private: std::string m_id;
    private: std::string m_code_name;
  };
}