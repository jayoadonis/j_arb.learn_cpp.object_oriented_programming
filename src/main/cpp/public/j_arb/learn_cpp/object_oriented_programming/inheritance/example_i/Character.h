#pragma once

#include <string>
#include <cstddef>
#include <algorithm>
#include <utility>

namespace j_arb::learn_cpp::object_oriented_programming::
  inheritance::example_i
{
  class Character
  {
    public: explicit Character() noexcept = default;
    public: explicit Character(
      std::string in_id,
      std::string in_code_name
    ) : m_id(std::move(in_id)),
        m_code_name(std::move(in_code_name))
    {
    }
    public: virtual ~Character() = default;
    protected: explicit Character(Character const& other) = default;    
    protected: Character(Character && other) noexcept = default;
    protected: Character& operator=(Character const& other) = default;    
    protected: Character& operator=(Character && other) noexcept = default;    

    public: virtual void set_id(std::string in_id)
    {
      this->m_id = std::move(in_id);
    }
    public: virtual std::string_view get_id() const&
    {
      return this->m_id.data();
    }
    public: virtual std::string get_id() && 
    {
      return std::move(this->m_id);
    }
    public: virtual void set_code_name(std::string in_code_name)
    {
      this->m_code_name = std::move(in_code_name);
    }
    public: virtual std::string_view get_code_name() const&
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