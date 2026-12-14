////////////////////////////////////////////////////////////////////////////////////

// chapter : Object-Oriented Programming

////////////////////////////////////////////////////////////////////////////////////

// content : Special Member Functions
//
// content : Container std::initializer_list
//
// content : Algorithm std::ranges::copy
//
// content : Deep and Shallow Copying
//
// content : Copy and Move Constructors
//
// content : Function std::exchange
//
// content : Copy and Move Operators =
//
// content : Self-Assignment Problem
//
// content : Pattern Copy-and-Swap
//
// content : Generating Special Member Functions
//
// content : Rules of 0, 3, 4 and 5

////////////////////////////////////////////////////////////////////////////////////

#include <print>
#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <algorithm>
#include <utility>
#include <cassert>

////////////////////////////////////////////////////////////////////////////////////

class Vector
{
public :

    Vector()
    {
        std::print("Vector:: Vector (1)\n");
    }

//  --------------------------------------------------------------------------------

    std::size_t capacity() const
    {
        return m_capacity;
    }

//  --------------------------------------------------------------------------------

    std::size_t size() const
    {
        return m_size;
    }

//  --------------------------------------------------------------------------------

    bool empty() const
    {
        return m_size == 0;
    }

//  --------------------------------------------------------------------------------

    void push_back(int value)
    {
        if (m_size == m_capacity)
        {
            constexpr std::size_t initial_capacity = 1;

            constexpr std::size_t growth_factor = 2;

            auto new_capacity = m_capacity == 0 ? initial_capacity : m_capacity * growth_factor;

            auto new_array = new int[new_capacity]{};

            for (std::size_t i = 0; i < m_size; ++i)
            {
                new_array[i] = m_array[i];
            }

            delete[] m_array;

            m_array    = new_array;
            m_capacity = new_capacity;
        }

        m_array[m_size] = value;

        ++m_size;
    }

//  --------------------------------------------------------------------------------

    void clear()
    {
        m_size = 0;
    }

//  --------------------------------------------------------------------------------

    Vector(std::initializer_list < int > list) : m_capacity(std::size(list)), m_size(std::size(list))
    {
        std::print("Vector:: Vector (2)\n");

        m_array = m_capacity ? new int[m_capacity]{} : nullptr;

        if (m_size > 0)
        {
            std::ranges::copy(list, m_array);
        }
    }

//  --------------------------------------------------------------------------------

    Vector(Vector const & other) : m_capacity(other.m_capacity), m_size(other.m_size)
    {
        std::print("Vector:: Vector (3)\n");

        m_array = m_capacity ? new int[m_capacity]{} : nullptr;

        if (m_size > 0)
        {
            std::ranges::copy(other.m_array, other.m_array + other.m_size, m_array);
        }
    }

//  --------------------------------------------------------------------------------

    Vector(Vector && other)
    :
        m_array(std::exchange(other.m_array,    nullptr)),

        m_capacity(std::exchange(other.m_capacity, 0   )),

        m_size (std::exchange(other.m_size,     0   ))
    {
        std::print("Vector:: Vector (4)\n");
    }

//  --------------------------------------------------------------------------------

   ~Vector()
    {
        std::print("Vector::~Vector\n");

        delete[] m_array;
    }

//  --------------------------------------------------------------------------------

//  auto & operator=(Vector const & other) // error
//  {
//      std::print("Vector::operator= (1)\n");
//
//      if (this != &other)
//      {
//          delete[] m_array;
//
//          m_array = (m_size = other.m_size) ? new int[m_size]{} : nullptr;
//
//          std::ranges::copy(other.m_array, other.m_array + other.m_size, m_array);
//      }
//
//      return *this;
//  }

//  --------------------------------------------------------------------------------

//  auto & operator=(Vector const & other) // bad
//  {
//      std::print("Vector::operator= (2)\n");
//
//      if (this != &other)
//      {
//          auto array = other.m_size ? new int[other.m_size]{} : nullptr;
//
//          std::ranges::copy(other.m_array, other.m_array + other.m_size, array);
//
//          delete[] std::exchange(m_array, array);
//
//          m_size = other.m_size;
//      }
//
//      return *this;
//  }

//  --------------------------------------------------------------------------------

//  auto & operator=(Vector && other) // bad
//  {
//      std::print("Vector::operator= (3)\n");
//
//      if (this != &other)
//      {
//          delete[] m_array;
//
//          m_array = std::exchange(other.m_array, nullptr);
//
//          m_size  = std::exchange(other.m_size,  0      );
//      }
//
//      return *this;
//  }

//  --------------------------------------------------------------------------------

    auto & operator=(Vector other)
    {
        std::print("Vector::operator= (4)\n");

        swap(other);

        return *this;
    }

//  --------------------------------------------------------------------------------

    void swap(Vector & other)
    {
        std::swap(m_array,    other.m_array   );

        std::swap(m_capacity, other.m_capacity);

        std::swap(m_size,     other.m_size    );
    }

private :

    int * m_array = nullptr;

    std::size_t m_capacity = 0;

    std::size_t m_size = 0;
};

////////////////////////////////////////////////////////////////////////////////////

void swap(Vector & lhs, Vector & rhs)
{
    lhs.swap(rhs);
}

////////////////////////////////////////////////////////////////////////////////////

int main()
{
    Vector vector_1;

    assert(vector_1.empty());
    assert(vector_1.size()     == 0);
    assert(vector_1.capacity() == 0);

    vector_1.push_back(1);
    vector_1.push_back(2);
    vector_1.push_back(3);

    assert(!vector_1.empty());
    assert(vector_1.size()     == 3);
    assert(vector_1.capacity() == 4);

    vector_1.clear();

    assert(vector_1.empty());
    assert(vector_1.size()     == 0);
    assert(vector_1.capacity() == 4);

    vector_1.push_back(4);

    assert(vector_1.size()     == 1);
    assert(vector_1.capacity() == 4);

    Vector vector_2 = { 1, 2, 3, 4, 5 };

    assert(vector_2.size()     == 5);
    assert(vector_2.capacity() == 5);

    Vector vector_3 = vector_2;

    assert(vector_3.size()     == 5);
    assert(vector_3.capacity() == 5);

    Vector vector_4 = std::move(vector_3);

    assert(vector_4.size()     == 5);
    assert(vector_4.capacity() == 5);

    assert(vector_3.empty());
    assert(vector_3.capacity() == 0);

//  --------------------------------------

    vector_3 = vector_2;

    assert(vector_3.size()     == 5);
    assert(vector_3.capacity() == 5);

    vector_4 = std::move(vector_3);

    assert(vector_4.size()     == 5);
    assert(vector_4.capacity() == 5);

    assert(vector_3.empty());
    assert(vector_3.capacity() == 0);

//  --------------------------------------

    vector_1.push_back(5);
    vector_1.push_back(6);
    vector_1.push_back(7);

    assert(vector_1.size()     == 4);
    assert(vector_1.capacity() == 4);

    vector_1.push_back(8);

    assert(vector_1.size()     == 5);
    assert(vector_1.capacity() == 8);

    swap(vector_1, vector_2);

    assert(vector_1.size()     == 5);
    assert(vector_1.capacity() == 5);

    assert(vector_2.size()     == 5);
    assert(vector_2.capacity() == 8);

    std::println("All vector tests passed");
}

////////////////////////////////////////////////////////////////////////////////////