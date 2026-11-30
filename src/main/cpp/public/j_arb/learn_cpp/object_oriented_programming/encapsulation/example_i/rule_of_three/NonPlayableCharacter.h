#pragma once
#include <cstddef>
#include <string_view>

namespace j_arb::learn_cpp::object_oriented_programming::
  encapsulation::example_i::rule_of_three
{
  class NonPlayableCharacter
  {
    public: explicit NonPlayableCharacter(
      std::string_view id = "", 
      std::string_view code_name = ""
    ) : m_id(nullptr), m_id_cap(0u), 
      m_code_name(nullptr), m_code_name_cap(0u)
    {
      this->set_id(id);
      this->set_code_name(code_name);
    }
    //REM: [1] Copy Ctor
    public: explicit NonPlayableCharacter(
      NonPlayableCharacter const& other
    ) : NonPlayableCharacter(other.get_id(), other.get_code_name()) 
    {
      this->m_id_cap = other.m_id_cap;
      this->m_code_name_cap = other.m_code_name_cap;
    }
    //REM: [2] Dtor
    public: ~NonPlayableCharacter()
    {
      delete[] this->m_id;
      delete[] this->m_code_name;
    }
    //REM: [3] Copy Assignment Operator
    public: NonPlayableCharacter& operator=(
      NonPlayableCharacter const& other
    ) 
    {
      if(this != &other)
      {
        this->set_id(other.get_id());
        this->set_code_name(other.get_code_name());
        this->m_id_cap = other.m_id_cap;
        this->m_code_name_cap = other.m_code_name_cap;
      }
      return *this;
    }
    private: void clear_id() noexcept
    {
      delete[] this->m_id;
      this->m_id = nullptr;
      this->m_id_cap = 0u;
    };
    public: void set_id(std::nullptr_t)
    {
      this->clear_id();
    }
    public: void set_id(std::string_view id) 
    {

      if(id.empty() || id.data() == nullptr)
      {
        this->clear_id();
        return;
      }

      if(this->m_id != nullptr 
        && this->m_id == id) return;

      std::size_t in_len = id.size();

      if(this->m_id_cap > in_len)
      {
        std::copy_n(
          id.data(), in_len, this->m_id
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
        id.data(), in_len, new_buff
      );
      new_buff[in_len] = '\0';

      delete[] this->m_id;
      this->m_id = new_buff;
      this->m_id_cap = new_cap;
    }
    private: void clear_code_name() noexcept
    {
      delete[] this->m_code_name;
      this->m_code_name = nullptr;
      this->m_code_name_cap = 0u;
    }
    public: void set_code_name(std::nullptr_t) 
    {
      this->clear_code_name();
    }
    public: void set_code_name(
      std::string_view code_name
    ) {
      if(code_name.empty() || code_name.data() == nullptr)
      {
        this->clear_code_name();
        return;
      }
      if(this->m_code_name != nullptr
        && this->m_code_name == code_name) return;

      std::size_t in_len = code_name.size();

      if(this->m_code_name != nullptr 
        && this->m_code_name_cap > in_len)
      {
        std::memmove(
          this->m_code_name, code_name.data(), in_len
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

      std::copy_n(
        code_name.data(), in_len, new_buff
      );
      new_buff[in_len] = '\0';

      delete[] this->m_code_name;
      this->m_code_name = new_buff;
      this->m_code_name_cap = new_cap;
    }
    public: std::string_view get_id() const&
    {
      return this->m_id 
        ? this->m_id : "";
    }
    public: char const* get_id() const&& = delete;
    public: char const* get_id() && = delete;
    public: std::string_view get_code_name() const&
    {
      return this->m_code_name
        ? this->m_code_name : "";
    }
    public: char const* get_code_name() const&& = delete;
    public: char const* get_code_name() && = delete;
    private: char* m_id;
    private: std::size_t m_id_cap;
    private: char* m_code_name;
    private: std::size_t m_code_name_cap;
  };
}