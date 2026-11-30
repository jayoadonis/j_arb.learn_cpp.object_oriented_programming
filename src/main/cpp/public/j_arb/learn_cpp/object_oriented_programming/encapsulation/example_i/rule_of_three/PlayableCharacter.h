#pragma once

#include <string>
#include <string_view>
#include <algorithm>
#include <cstddef>

namespace j_arb::learn_cpp::object_oriented_programming::encapsulation::example_i::rule_of_three
{
  class PlayableCharacter
  {
    public: explicit PlayableCharacter(
      std::string_view id = "",
      std::string_view code_name = ""
    ) : m_code_name(nullptr), m_code_name_cap(0u) {
      this->set_id(id);
      this->set_code_name(code_name);
    }
    //REM: [1] Dtor
    public: ~PlayableCharacter()
    {
      delete[] this->m_code_name;
    }
    //REM: [2] Copy Ctor
    public: explicit PlayableCharacter(
      PlayableCharacter const& other
    ) : PlayableCharacter(other.m_id, other.m_code_name)
    {
      this->m_code_name_cap = other.m_code_name_cap;
    }
    //REM: [3] Copy Assignment Operator
    public: PlayableCharacter& operator=(
      PlayableCharacter const& other ) 
    {
      if (&other != this)
      {
        this->set_id(other.m_id);
        this->set_code_name(other.m_code_name);
        this->m_code_name_cap = other.m_code_name_cap;
      }
      return *this;
    }
    public: void set_id(std::nullptr_t)
    {
      this->m_id.clear();
    }
    public: void set_id(std::string_view id)
    {
      if (this->m_id == id) return;
      this->m_id = id;
    }
    public: void set_code_name(std::nullptr_t)
    {
      delete[] this->m_code_name;
      this->m_code_name = nullptr;
      this->m_code_name_cap = 0;
    }
    public: void set_code_name(
      std::string_view code_name
    ) {
      if (code_name.empty())
      {
        delete[] this->m_code_name;
        this->m_code_name = nullptr;
        this->m_code_name_cap = 0;
        return;
      }
      if (this->m_code_name != nullptr
        && this->m_code_name == code_name) return;

      std::size_t in_len = code_name.size();

      if (this->m_code_name != nullptr
        && this->m_code_name_cap > in_len)
      {
        std::copy_n(code_name.data(), in_len, this->m_code_name);
        std::fill_n(this->m_code_name + in_len, this->m_code_name_cap - in_len, '\0');
        // this->m_code_name[in_len] = '\0';
        return;
      }

      const std::size_t new_cap = in_len + 1;
      char* new_buff = new char[new_cap];
      new_buff[in_len] = '\0';

      std::copy_n(code_name.data(), in_len, new_buff);

      delete[] this->m_code_name;
      this->m_code_name = new_buff;
      this->m_code_name_cap = new_cap;
    }
    public: std::string_view get_id() const&
    {
      return this->m_id;
    }
    public: std::string_view get_code_name() const&
    {
      return this->m_code_name
        ? this->m_code_name
        : "";
    }
    private: std::string m_id;
    private: char* m_code_name;
    private: std::size_t m_code_name_cap;
  };
}


