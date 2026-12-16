

#include <catch2/catch_test_macros.hpp>
#include <boost/multiprecision/cpp_dec_float.hpp>

#include <iostream>

TEST_CASE("TEST_BOOST_MULTIPRECISION", "[.unit]")
{
  using DecFloatDigit100 = boost::multiprecision::number<
    boost::multiprecision::cpp_dec_float<100>
  >;

  SECTION("I")
  {
    DecFloatDigit100 massive_i(
      "18000000000000000000.12345678901234567890"
    );

    std::string m_i_scientific_str = 
      massive_i.str(18, std::ios_base::scientific);
    std::string m_ii_fixed_str = 
      massive_i.str(18, std::ios_base::fixed);

    std::cout << "101::: " << massive_i << "\n";
    std::cout << "102::: " << m_i_scientific_str << "\n";
    std::cout << std::scientific << std::setprecision(18);
    std::cout << "103::: " << massive_i << "\n";
    std::cout << "104::: " << m_ii_fixed_str << "\n";
    std::cout << std::fixed << std::setprecision(18);
    std::cout << "105::: " << massive_i << "\n";
  }
}