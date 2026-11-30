#ifndef J_ARB_LEARN_CPP_OBJECT_ORIENTED_PROGRAMMING_ENCAPSULATION_EXAMPLE_I_RULE_OF_ZERO_PLAYABLE_CHARACTER_H
#define J_ARB_LEARN_CPP_OBJECT_ORIENTED_PROGRAMMING_ENCAPSULATION_EXAMPLE_I_RULE_OF_ZERO_PLAYABLE_CHARACTER_H

#include <string>
#include <string_view>

namespace j_arb::learn_cpp::object_oriented_programming::encapsulation::example_i::rule_of_zero
{
  class PlayableCharacter
  {
    public: explicit PlayableCharacter(
      std::string_view id = "", std::string code_name = ""
    ) : m_id(nullptr), m_id_cap(0u), 
      m_code_name(std::move(code_name))
    {
      this->set_id(id);
    }
    public: void set_id(std::string_view in_id)
    {
      if (in_id.empty())
      {
        this->m_id.reset();
        this->m_id_cap = 0u;
        return;
      }
      std::size_t in_len = in_id.size();
      if (this->m_id != nullptr)
      {
        if (std::string_view(this->m_id.get()) == in_id)
        {
          return;
        }
        if (this->m_id_cap > in_len)
        {
          std::memmove(
            this->m_id.get(), in_id.data(), in_len
          );
          std::fill_n(
            this->m_id.get() + in_len,
            this->m_id_cap - in_len,
            '\0'
          );
          return;
        }
      }
      std::unique_ptr<char[]> new_buff{ 
        new char[in_len + 1] 
      };
      std::memcpy(new_buff.get(), in_id.data(), in_len);
      new_buff[in_len] = '\0';
      this->m_id = std::move(new_buff);
      this->m_id_cap = in_len + 1;
    }
    public: void set_code_name(std::string code_name)
    {
      this->m_code_name = std::move(code_name);
    }
    public: std::string_view get_id() const&
    {
      return this->m_id
        ? this->m_id.get() : std::string_view{};
    }
    public: std::string get_id() const&& = delete;
    public: std::string get_id()&&
    {
      if (this->m_id == nullptr) return {};

      std::string result{ this->m_id.get() };
      this->m_id.reset();
      this->m_id_cap = 0u;
      return result;
    }
    public: std::string_view get_code_name() const&
    {
      return this->m_code_name;
    }
    public: std::string get_code_name() const&& = delete;
    public: std::string get_code_name()&&
    {
      return std::move(this->m_code_name);
    }
    private: std::unique_ptr<char[]> m_id; //REM: unique_ptr mem-attr with Rule-of-0, the current class is implicitly only moveable;
    private: std::size_t m_id_cap;
    private: std::string m_code_name;
  };
}

#endif