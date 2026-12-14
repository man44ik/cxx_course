#include "Rational.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <filesystem>
#include <format>
#include <functional>
#include <future>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <random>
#include <ranges>
#include <regex>
#include <set>
#include <string>
#include <thread>
#include <unordered_map>

Rational & Rational::operator+=(Rational const & other)
{
    auto lcm = std::lcm(m_den, other.m_den);

    m_num = m_num * (lcm / m_den) + other.m_num * (lcm / other.m_den);

    m_den = lcm;

    reduce();

    return *this;
}

void Rational::reduce()
{
    if (m_den < 0)
    {
        m_num = -m_num;

        m_den = -m_den;
    }

    auto gcd = std::gcd(m_num, m_den);

    m_num /= gcd;

    m_den /= gcd;
}

std::istream & operator>>(std::istream & stream, Rational & rational)
{
    return (stream >> rational.m_num).ignore() >> rational.m_den;
}

std::ostream & operator<<(std::ostream & stream, Rational const & rational)
{
    return stream << rational.m_num << '/' << rational.m_den;
}

