#include <string>
#include <ostream>
#include <print>
#include <utility>
#include <memory>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <cassert>

////////////////////////////////////////////////////////////////////////////////////

class Game_object
{
public:
    virtual ~Game_object() = default;

//  --------------------------------------------------------------------------------

    virtual std::string const & name() const = 0;

    virtual int strength() const = 0;

    virtual void report
    (
        std::ostream & stream,
        std::string const & indent
    ) const = 0;

//  --------------------------------------------------------------------------------

    void take_turn()
    {
        std::print("Turn: {}\n", name());

        prepare();
        act();
        finish();
    }

protected:
    virtual void prepare() {}

    virtual void act() = 0;

    virtual void finish() {}
};

////////////////////////////////////////////////////////////////////////////////////

class Unit : public Game_object
{
public:
    Unit(std::string name, int strength)
    :
        m_name(std::move(name)),
        m_strength(strength)
    {}

//  --------------------------------------------------------------------------------

    std::string const & name() const override
    {
        return m_name;
    }

//  --------------------------------------------------------------------------------

    int strength() const override
    {
        return m_strength;
    }

//  --------------------------------------------------------------------------------

    void report
    (
        std::ostream & stream,
        std::string const & indent
    ) const override
    {
        stream << indent << "Unit " << m_name
               << " (strength = " << m_strength << ")\n";
    }

protected:
    void act() override
    {
        std::print("  {} attacks with strength {}\n", m_name, m_strength);
    }

private:
    std::string m_name;

    int m_strength = 0;
};

////////////////////////////////////////////////////////////////////////////////////

class Army : public Game_object
{
public:
    explicit Army(std::string name) : m_name(std::move(name))
    {}

//  --------------------------------------------------------------------------------

    void add(std::unique_ptr<Game_object> child)
    {
        if (!child)
        {
            throw std::invalid_argument("child is null");
        }

        m_children.push_back(std::move(child));
    }

//  --------------------------------------------------------------------------------

    std::string const & name() const override
    {
        return m_name;
    }

//  --------------------------------------------------------------------------------

    int strength() const override
    {
        auto result = 0;

        for (auto const & child : m_children)
        {
            result += child->strength();
        }

        return result;
    }

//  --------------------------------------------------------------------------------

    void report
    (
        std::ostream & stream,
        std::string const & indent
    ) const override
    {
        stream << indent << "Army " << m_name << '\n';

        for (auto const & child : m_children)
        {
            child->report(stream, indent + "  ");
        }
    }

protected:
    void act() override
    {
        for (auto const & child : m_children)
        {
            child->take_turn();
        }
    }

private:
    std::string m_name;

    std::vector<std::unique_ptr<Game_object>> m_children;
};

////////////////////////////////////////////////////////////////////////////////////

class Unit_builder
{
public:
    Unit_builder & name(std::string const & value)
    {
        m_name = value;

        return *this;
    }

//  --------------------------------------------------------------------------------

    Unit_builder & strength(int value)
    {
        m_strength = value;

        return *this;
    }

//  --------------------------------------------------------------------------------

    std::unique_ptr<Unit> build() const
    {
        if (m_name.empty())
        {
            throw std::invalid_argument("unit name is empty");
        }

        if (m_strength <= 0)
        {
            throw std::invalid_argument("unit strength must be positive");
        }

        return std::make_unique<Unit>(m_name, m_strength);
    }

private:
    std::string m_name;

    int m_strength = 0;
};

////////////////////////////////////////////////////////////////////////////////////

class Counting_unit : public Game_object
{
public:
    Counting_unit(std::string name, int strength)
    :
        m_name(std::move(name)),
        m_strength(strength)
    {}

//  --------------------------------------------------------------------------------

    std::string const & name() const override
    {
        return m_name;
    }

//  --------------------------------------------------------------------------------

    int strength() const override
    {
        return m_strength;
    }

//  --------------------------------------------------------------------------------

    int count() const
    {
        return m_count;
    }

//  --------------------------------------------------------------------------------

    void report
    (
        std::ostream & stream,
        std::string const & indent
    ) const override
    {
        stream << indent << "Counting unit " << m_name << '\n';
    }

protected:
    void act() override
    {
        ++m_count;
    }

private:
    std::string m_name;

    int m_strength = 0;

    int m_count = 0;
};

////////////////////////////////////////////////////////////////////////////////////

template <typename F>
bool throws_invalid_argument(F function)
{
    try
    {
        function();
    }
    catch (std::invalid_argument const &)
    {
        return true;
    }

    return false;
}

////////////////////////////////////////////////////////////////////////////////////

int main()
{
    auto archer = Unit_builder{}.name("Archer").strength(10).build();
    auto knight = Unit_builder{}.name("Knight").strength(20).build();

    Army army("Main army");

    army.add(std::move(archer));
    army.add(std::move(knight));

    assert(army.strength() == 30);

//  --------------------------------------------------------------------------------

    auto group = std::make_unique<Army>("Scout group");

    group->add(Unit_builder{}.name("Scout").strength(5).build());

    army.add(std::move(group));

    assert(army.strength() == 35);

//  --------------------------------------------------------------------------------

    std::stringstream stream;

    army.report(stream, "");

    auto const text = stream.str();

    assert(text.find("Main army") != std::string::npos);
    assert(text.find("Archer") != std::string::npos);
    assert(text.find("Knight") != std::string::npos);
    assert(text.find("Scout group") != std::string::npos);
    assert(text.find("Scout") != std::string::npos);

    assert(text.find("  Unit Archer") != std::string::npos);
    assert(text.find("  Army Scout group") != std::string::npos);
    assert(text.find("    Unit Scout") != std::string::npos);

//  --------------------------------------------------------------------------------

    army.take_turn();

//  --------------------------------------------------------------------------------

    Army empty_army("Empty army");

    assert(empty_army.strength() == 0);

    std::stringstream empty_stream;

    empty_army.report(empty_stream, "");

    assert(empty_stream.str().find("Empty army") != std::string::npos);

//  --------------------------------------------------------------------------------

    Counting_unit counter("Counter", 1);

    assert(counter.count() == 0);

    counter.take_turn();

    assert(counter.count() == 1);

//  --------------------------------------------------------------------------------

    Army counting_army("Counting army");

    auto counter_1 = std::make_unique<Counting_unit>("C1", 1);
    auto counter_2 = std::make_unique<Counting_unit>("C2", 2);

    auto * counter_1_ptr = counter_1.get();
    auto * counter_2_ptr = counter_2.get();

    counting_army.add(std::move(counter_1));
    counting_army.add(std::move(counter_2));

    assert(counting_army.strength() == 3);

    counting_army.take_turn();

    assert(counter_1_ptr->count() == 1);
    assert(counter_2_ptr->count() == 1);

//  --------------------------------------------------------------------------------

    Army null_army("Null army");

    assert(throws_invalid_argument([&null_army] {
        null_army.add(nullptr);
    }));

//  --------------------------------------------------------------------------------

    Unit_builder reusable_builder;

    auto first = reusable_builder.name("First").strength(1).build();
    auto second = reusable_builder.strength(2).name("Second").build();

    assert(first->name() == "First");
    assert(first->strength() == 1);
    assert(second->name() == "Second");
    assert(second->strength() == 2);

//  --------------------------------------------------------------------------------

    assert(throws_invalid_argument([] {
        Unit_builder{}.build();
    }));

    assert(throws_invalid_argument([] {
        Unit_builder{}.name("").strength(1).build();
    }));

    assert(throws_invalid_argument([] {
        Unit_builder{}.name("Invalid").strength(0).build();
    }));

    assert(throws_invalid_argument([] {
        Unit_builder{}.name("Invalid").strength(-1).build();
    }));

    return 0;
}
