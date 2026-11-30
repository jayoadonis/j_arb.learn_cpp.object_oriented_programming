#pragma once

#include <cstddef>
#include <algorithm>
#include <string>
#include <string_view>

namespace j_arb::learn_cpp::object_oriented_programming::
  encapsulation::example_i::rule_of_five
{
  class NonPlayableCharacter
  {
    public: explicit NonPlayableCharacter(
      std::string_view id = "",
      std::string_view code_name = ""
    ) : m_id_ptr(nullptr), m_id_cap(0u),
      m_code_name_ptr(nullptr), m_code_name_cap(0u)
    {
      this->set_id(id);
      this->set_code_name(code_name);
    }
    //REM: [1] Copy Ctor
    public: explicit NonPlayableCharacter(
      NonPlayableCharacter const& other
    ) : NonPlayableCharacter(other.get_id(), other.get_code_name())
    {
    }
    //REM: [2] Move Ctor
    public: explicit NonPlayableCharacter(
      NonPlayableCharacter && other
    ) noexcept : m_id_ptr(other.m_id_ptr), m_id_cap(other.m_id_cap),
      m_code_name_ptr(other.m_code_name_ptr), 
      m_code_name_cap(other.m_code_name_cap)
    {
      other.m_id_ptr = nullptr;
      other.m_id_cap = 0u;

      other.m_code_name_ptr = nullptr;
      other.m_code_name_cap = 0u;
    }
    //REM: [3] Dtor
    public: ~NonPlayableCharacter()
    {
      delete[] this->m_id_ptr;
      delete[] this->m_code_name_ptr;
    }
    //REM: [4] Copy Assignment Operator
    public: NonPlayableCharacter& operator=(
      NonPlayableCharacter const& other)
    {
      if(this != &other)
      {
        this->set_id(other.get_id());
        this->set_code_name(other.get_code_name());
      }
      return *this;
    }
    //REM: [5] Move Assignment Operator
    public: NonPlayableCharacter& operator=(
      NonPlayableCharacter && other) noexcept
    {
      if(this != &other)
      {
        this->clear_id();
        this->m_id_ptr = other.m_id_ptr;
        this->m_id_cap = other.m_id_cap;
        other.m_id_ptr = nullptr;
        other.m_id_cap = 0u;

        this->clear_code_name();
        this->m_code_name_ptr = other.m_code_name_ptr;
        this->m_code_name_cap = other.m_code_name_cap;
        other.m_code_name_ptr = nullptr;
        other.m_code_name_cap = 0u;
      }
      return *this;
    }
    private: void clear_id()
    {
      delete[] this->m_id_ptr;
      this->m_id_ptr = nullptr;
      this->m_id_cap = 0u;
    }
    public: void set_id(std::string_view in_id)
    {
      if(in_id.empty())
      {
        this->clear_id();
        return;
      } 
      std::size_t in_len = in_id.size();
      if(this->m_id_ptr != nullptr)
      {
        if(this->m_id_ptr == in_id)
        {
          return;
        }
        if(this->m_id_cap > in_len)
        {
          std::memmove(
            this->m_id_ptr, in_id.data(), in_len
          );
          //REM: for sensitive data
          std::fill_n(
            this->m_id_ptr + in_len,
            this->m_id_cap - in_len,
            '\0'
          );
          return;
        }
      }

      std::size_t new_cap = in_len + 1;

      char* new_buff = new char[new_cap];

      std::copy_n(
        in_id.data(), in_len, new_buff
      );

      new_buff[in_len] = '\0';

      this->clear_id();
      this->m_id_ptr = new_buff;
      this->m_id_cap = new_cap;
    }
    private: void clear_code_name()
    {
      delete[] this->m_code_name_ptr;
      this->m_code_name_ptr = nullptr;
      this->m_code_name_cap = 0u;
    }
    public: void set_code_name(std::string_view in_code_name)
    {
      if(in_code_name.empty())
      {
        this->clear_code_name();
        return;
      }
      std::size_t in_len = in_code_name.size();
      if(this->m_code_name_ptr != nullptr)
      {
        if(this->m_code_name_ptr == in_code_name)
          return;
        if(this->m_code_name_cap > in_len)
        {
          std::memmove(
            this->m_code_name_ptr,
            in_code_name.data(),
            in_len
          );
          //REM: for sensitive data
          std::fill_n(
            this->m_code_name_ptr + in_len,
            this->m_code_name_cap - in_len,
            '\0'
          );
          return;
        }
      }
      std::size_t new_cap = in_len + 1;
      char* new_buff = new char[new_cap];
      std::copy_n(
        in_code_name.data(), 
        in_len,
        new_buff
      );
      new_buff[in_len] = '\0';
      this->clear_code_name();
      this->m_code_name_ptr = new_buff;
      this->m_code_name_cap = new_cap;
    }
    // public: void get_id() const&& = delete;
    public: std::string get_id() &&
    {
      if(this->m_id_ptr == nullptr)
        return {};
      
      std::string result{this->m_id_ptr};
      this->clear_id();
      return result; //REM: Allows NRVO; becomes `x-value` if NRVO doesn't happen
    }
    public: std::string_view get_id() const& noexcept
    {
      return this->m_id_ptr
        ? this->m_id_ptr : std::string_view{};
    }
    // public: void get_id() const&& = delete;
    public: std::string get_code_name() && noexcept
    {
      if(this->m_code_name_ptr == nullptr)
        return {};

      std::string result{this->m_code_name_ptr};
      this->clear_code_name();
      return result;//REM: Allows NRVO; becomes `x-value` if NRVO doesn't happen
    }
    public: std::string_view get_code_name() const&
    {
      return this->m_code_name_ptr
        ? this->m_code_name_ptr : std::string_view{};
    }
    private: char* m_id_ptr;
    private: std::size_t m_id_cap;
    private: char* m_code_name_ptr;
    private: std::size_t m_code_name_cap;
  };
}