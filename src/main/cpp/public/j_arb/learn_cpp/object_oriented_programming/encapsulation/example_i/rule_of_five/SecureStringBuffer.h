#pragma once

#include <string>
#include <string_view>
#include <cstddef>
#include <algorithm>
#include <utility>

namespace j_arb::learn_cpp::object_oriented_programming::
  encapsulation::example_i::rule_of_five
{
  class SecureStringBuffer {
    public: SecureStringBuffer() noexcept = default;

    public: explicit SecureStringBuffer(std::string_view sv) {
      this->assign(sv);
    }

    //REM: [1] Copy Ctor
    public: SecureStringBuffer(const SecureStringBuffer& other) {
      this->assign(other.view());
    }

    //REM: [2] Move Ctor
    public: SecureStringBuffer(SecureStringBuffer&& other) noexcept
      : m_ptr(std::exchange(other.m_ptr, nullptr)),
      m_len(std::exchange(other.m_len, 0u)),
      m_cap(std::exchange(other.m_cap, 0u)) {
    }

    //REM: [3] Dtor
    public: ~SecureStringBuffer() {
      this->clear();
    }

    //REM: [4] Copy Assignment Operator
    public: SecureStringBuffer& operator=(const SecureStringBuffer& other) {
      if (this != &other) {
        this->assign(other.view());
      }
      return *this;
    }

    //REM: [5] Move Assignment Operator
    public: SecureStringBuffer& operator=(SecureStringBuffer&& other) noexcept {
      if (this != &other) {
        this->clear();
        m_ptr = std::exchange(other.m_ptr, nullptr);
        m_len = std::exchange(other.m_len, 0u);
        m_cap = std::exchange(other.m_cap, 0u);
      }
      return *this;
    }

    private: void clear() noexcept {
      if (m_ptr != nullptr) {
        //REM: Wipe sensitive data before freeing
        std::fill_n(m_ptr, m_cap, '\0');
        delete[] m_ptr;
        m_ptr = nullptr;
        m_len = 0u;
        m_cap = 0u;
      }
    }

    public: void assign(std::string_view sv) {
      if (sv.empty()) {
        this->clear();
        return;
      }

      const std::size_t new_len = sv.size();

      if(m_ptr != nullptr 
        && m_ptr == sv.data()
        && m_len == new_len)
        return;

      if (m_ptr != nullptr && m_cap > new_len) {
        std::memmove(
          m_ptr, sv.data(), new_len
        );
        std::fill_n(
          m_ptr + new_len,
          m_cap - new_len,
          '\0'
        );
        m_len = new_len;
        return;
      }

      const std::size_t new_cap = new_len + 1;
      char* new_buff = new char[new_cap];
      std::copy_n(
        sv.data(), new_len, new_buff
      );
      new_buff[new_len] = '\0';

      this->clear();
      m_ptr = new_buff;
      m_len = new_len;
      m_cap = new_cap;
    }

    public: [[nodiscard]] std::string_view view() const noexcept {
      return m_ptr ? std::string_view{ m_ptr, m_len } : std::string_view{};
    }

    public: [[nodiscard]] std::string extract()&& {
      if (m_ptr == nullptr) return {};
      std::string result{ m_ptr, m_len };
      this->clear();
      return result;
    }

    private: char* m_ptr = nullptr;
    private: std::size_t m_len = 0u;
    private: std::size_t m_cap = 0u;
  };
}