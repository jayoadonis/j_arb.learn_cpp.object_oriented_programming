#pragma once

#include <cstddef>
#include <string_view>
#include <string>
#include <iostream>

namespace j_arb::learn_cpp::object_oriented_programming::
  encapsulation::example_i::rule_of_five
{
  class PlayableCharacter
  {
    public: explicit PlayableCharacter(
      std::string_view id = "",
      std::string_view code_name = ""
    ) : m_id(nullptr), m_id_cap(0u),
      m_code_name(nullptr), m_code_name_cap(0u)
    {
      this->set_id(id);
      this->set_code_name(code_name);
    }
    //REM: [1] Copy Ctor
    public: explicit PlayableCharacter(
      PlayableCharacter const& other
    ) : PlayableCharacter(other.get_id(), other.get_code_name())
    {
      this->m_id_cap = other.m_id_cap;
      this->m_code_name_cap = other.m_code_name_cap;
    }
    //REM: [2] Move Ctor
    public: explicit PlayableCharacter(
      PlayableCharacter&& other
    ) : m_id(other.m_id), m_id_cap(other.m_id_cap),
      m_code_name(other.m_code_name),
      m_code_name_cap(other.m_code_name_cap)
    {
      other.m_id = nullptr;
      other.m_id_cap = 0u;
      other.m_code_name = nullptr;
      other.m_code_name_cap = 0u;
    }
    //REM: [3] Dtor
    public: ~PlayableCharacter()
    {
      delete[] this->m_id;
      delete[] this->m_code_name;
    }
    private: void clear_id()
    {
      delete[] this->m_id;
      this->m_id = nullptr;
      this->m_id_cap = 0u;
    }
    //REM: [4] Copy Assignment Operator
    public: PlayableCharacter& operator=(
      PlayableCharacter const& other)
    {
      if (this != &other)
      {
        this->set_id(other.get_id());
        this->m_id_cap = other.m_id_cap;
        this->set_code_name(other.get_code_name());
        this->m_code_name_cap = other.m_code_name_cap;
      }
      return *this;
    }
    //REM: [5] Move Assignment Operator
    public: PlayableCharacter& operator=(
      PlayableCharacter&& other)
    {
      if (this != &other)
      {
        this->clear_id();
        this->m_id = other.m_id;
        this->m_id_cap = other.m_id_cap;
        other.m_id = nullptr;
        other.m_id_cap = 0u;

        this->clear_code_name();
        this->m_code_name = other.m_code_name;
        this->m_code_name_cap = other.m_code_name_cap;
        other.m_code_name = nullptr;
        other.m_code_name_cap = 0u;
      }
      return *this;
    }
    public: void set_id(std::string_view in_id)
    {
      if (in_id.empty() || in_id.data() == nullptr)
      {
        this->clear_id();
        return;
      }
      //REM: WARNING: current{ TC: O(N) }, alternative{ TC: O(1) `check both address & len }`
      if (this->m_id != nullptr
        && this->m_id == in_id)
      {
        return;
      }

      std::size_t in_len = in_id.size();

      if (this->m_id != nullptr
        && this->m_id_cap > in_len)
      {
        std::memmove(
          this->m_id, in_id.data(), in_len
        );
        std::fill_n(
          this->m_id + in_len,
          this->m_id_cap - in_len,
          '\0'
        );
        return;
      }

      std::size_t new_cap = in_len + 1;

      char* new_buff = new char[new_cap];

      std::copy_n(
        in_id.data(), in_len, new_buff
      );
      new_buff[in_len] = '\0';

      this->clear_id();
      this->m_id = new_buff;
      this->m_id_cap = new_cap;
    }
    public: std::string_view get_id() const&
    {
      return this->m_id
        ? this->m_id : std::string_view{};
    }
    public: std::string get_id()&&
    {
      return std::string(this->get_id());
    }
    public: std::string get_id() const&& = delete;
    public: void clear_code_name() noexcept
    {
      delete[] this->m_code_name;
      this->m_code_name = nullptr;
      this->m_code_name_cap = 0u;
    }
    public: void set_code_name(
      std::string_view in_code_name
    ) {
      if (in_code_name.empty()
        || in_code_name.data() == nullptr)
      {
        this->clear_code_name();
        return;
      }
      if (this->m_code_name != nullptr
        && this->m_code_name == in_code_name)
      {
        return;
      }
      std::size_t in_len = in_code_name.size();
      if (this->m_code_name != nullptr
        && this->m_code_name_cap > in_len)
      {
        std::memmove(
          this->m_code_name, in_code_name.data(), in_len
        );
        std::fill_n(
          this->m_code_name + in_len,
          this->m_code_name_cap - in_len,
          '\0'
        );
        return;
      }

      std::size_t new_cap = in_len + 1;

      char* new_buff = new char[new_cap];

      std::copy_n(in_code_name.data(), in_len, new_buff);

      new_buff[in_len] = '\0';

      this->clear_code_name();
      this->m_code_name = new_buff;
      this->m_code_name_cap = new_cap;
    }
    public: std::string_view get_code_name() const&
    {
      return this->m_code_name
        ? this->m_code_name : std::string_view{};
    }
    public: std::string get_code_name()&&
    {
      return std::string(this->get_code_name());
    }
    public: std::string get_code_name() const&& = delete;
    private: char* m_id;
    private: std::size_t m_id_cap;
    private: char* m_code_name;
    private: std::size_t m_code_name_cap;
  };
}