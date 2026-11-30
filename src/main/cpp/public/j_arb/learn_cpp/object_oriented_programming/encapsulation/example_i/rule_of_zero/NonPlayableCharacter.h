#pragma once

#include <string>
#include <string_view>

namespace j_arb::learn_cpp::object_oriented_programming::encapsulation::example_i::rule_of_zero
{
  class NonPlayableCharacter
  {
    public: explicit NonPlayableCharacter(
      std::string id = "", std::string code_name = ""
    ) : m_id(std::move(id)), m_code_name(std::move(code_name)) 
    {
    }
    public: explicit NonPlayableCharacter(
      std::nullptr_t, std::nullptr_t
    ) : NonPlayableCharacter()
    {
    }
    public: explicit NonPlayableCharacter(
      std::nullptr_t, std::string code_name
    ) : NonPlayableCharacter("", std::move(code_name))
    {
    }
    public: explicit NonPlayableCharacter(
      std::string id, std::nullptr_t
    ) : NonPlayableCharacter(std::move(id), "")
    {
    }
    public: void set_id(std::string id)
    {
      if(this->m_id == id) return;
      this->m_id = std::move(id);
    }
    public: void set_id(std::nullptr_t)
    {
      if(this->m_id.empty()) return;
      this->m_id.clear();
    }
    public: void set_id(std::string id) const = delete;
    public: void set_code_name(std::string code_name)
    {
      if(this->m_code_name == code_name) return;
      this->m_code_name = std::move(code_name);
    }
    public: void set_code_name(std::nullptr_t)
    {
      if(this->m_code_name.empty()) return;
      this->m_code_name.clear();
    }
    public: void set_code_name(std::string code_name) const = delete;
    public: std::string_view get_id() const&
    {
      return this->m_id;
    }
    public: std::string get_id() const&& = delete;
    public: std::string get_id() &&
    {
      return std::move(this->m_id);
    }
    public: std::string_view get_code_name() const&
    {
      return this->m_code_name;
    }
    public: std::string get_code_name() const&& = delete;
    public: std::string get_code_name() &&
    {
      return std::move(this->m_code_name);
    }
    private: std::string m_id;
    private: std::string m_code_name;
  };
}