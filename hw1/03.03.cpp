#include <print>
#include <cassert>

class List
{
public:
    bool empty() const
    {
        return m_first_node == nullptr;
    }

    void show() const
    {
        if (empty()) {
            std::print("{{ }}");
            return;
        }

        Node* ptr = m_first_node;
        std::print("{{{}", ptr->value);
        while (ptr != m_last_node) {
            ptr = ptr->next_node;
            std::print(", {}", ptr->value);
        } 
        std::println("}}");
    }

    void push_front(const int value)
    {
        Node* new_node = new Node;
        new_node->value = value;
        new_node->next_node = m_first_node;
    
        if(empty()) m_last_node = new_node;
        m_first_node = new_node;
    }

    void push_back(const int value)
    {
        Node* new_node = new Node;
        new_node->value = value;
        new_node->next_node = nullptr;

        if (empty()) m_first_node = new_node;
        else m_last_node->next_node = new_node;
        m_last_node = new_node;
    }

    int pop_front()
    {
        assert(!empty());
        Node* delete_node = m_first_node;
        int value = delete_node->value;

        m_first_node = delete_node->next_node;
        delete delete_node;

        if (m_first_node == nullptr) m_last_node = nullptr;

        return value;
    }

    int pop_back()
    {
        assert(!empty());
        int value = m_last_node->value;

        if (m_first_node == m_last_node) {
            delete m_last_node;
            m_first_node = nullptr;
            m_last_node  = nullptr;
            return value;
        }

        Node* new_last_node = m_first_node;
        while (new_last_node->next_node != m_last_node) 
                new_last_node = new_last_node->next_node;

        delete m_last_node;
        new_last_node->next_node = nullptr;
        m_last_node = new_last_node;

        return value;
    }

    int get()
    {
        assert(!empty());

        Node* slow_ptr = m_first_node;
        Node* fast_ptr = m_first_node;
        while (fast_ptr != nullptr && fast_ptr->next_node != nullptr) {
            slow_ptr = slow_ptr->next_node;
            fast_ptr = fast_ptr->next_node->next_node;
        }

        return slow_ptr->value;
    }

    ~List()
    {
        Node* actual_node = m_first_node;
        Node* next_node;
        while (actual_node != nullptr) {
            next_node = actual_node->next_node;
            delete actual_node;
            actual_node = next_node;
        }
    }

private:
    struct Node
    {
        int value;
        Node* next_node;
    };

    Node* m_first_node = nullptr;
    Node* m_last_node  = nullptr;
};

void test_empty()
{
    List list{};

    assert(list.empty());

    list.push_back(1);

    assert(!list.empty());

    assert(list.pop_back() == 1);
    assert(list.empty());

    std::print("empty test passed\n");
}

void test_show()
{
    List list{};

    list.show();
    std::println();

    list.push_back(1);
    list.show();

    list.push_back(2);
    list.push_back(3);
    list.show();

    std::print("show test passed\n");
}

void test_push_front()
{
    List list{};

    list.push_front(3);
    list.push_front(2);
    list.push_front(1);

    assert(!list.empty());
    assert(list.get() == 2);

    assert(list.pop_front() == 1);
    assert(list.pop_front() == 2);
    assert(list.pop_front() == 3);
    assert(list.empty());

    std::print("push_front test passed\n");
}

void test_push_back()
{
    List list{};

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    assert(!list.empty());
    assert(list.get() == 2);

    assert(list.pop_front() == 1);
    assert(list.pop_back() == 3);
    assert(list.get() == 2);
    assert(list.pop_front() == 2);
    assert(list.empty());

    std::print("push_back test passed\n");
}

void test_pop_front()
{
    List list{};

    list.push_back(1);

    assert(list.pop_front() == 1);
    assert(list.empty());

    list.push_back(1);
    list.push_back(2);

    assert(list.pop_front() == 1);
    assert(list.pop_front() == 2);
    assert(list.empty());

    std::print("pop_front test passed\n");
}

void test_pop_back()
{
    List list{};

    list.push_back(1);

    assert(list.pop_back() == 1);
    assert(list.empty());

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    assert(list.pop_back() == 3);
    assert(list.pop_back() == 2);
    assert(list.pop_back() == 1);
    assert(list.empty());

    std::print("pop_back test passed\n");
}

void test_get()
{
    List list{};

    list.push_back(7);

    assert(list.get() == 7);

    list.push_back(8);

    assert(list.get() == 8);

    list.push_back(9);

    assert(list.get() == 8);

    list.push_back(10);

    assert(list.get() == 9);

    std::print("get test passed\n");
}

void test_destructor()
{
    {
        List list{};

        list.push_back(1);
        list.push_front(0);
        list.push_back(2);
        list.push_back(3);
    }

    std::print("destructor test passed\n");
}

void test_integration()
{
    List list{};

    list.push_back(2);
    list.push_front(1);
    list.push_back(3);
    list.push_front(0);

    assert(list.get() == 2);

    assert(list.pop_front() == 0);
    assert(list.pop_back() == 3);

    assert(list.get() == 2);

    assert(list.pop_back() == 2);
    assert(list.pop_front() == 1);
    assert(list.empty());

    list.push_back(42);

    assert(list.get() == 42);
    assert(list.pop_back() == 42);
    assert(list.empty());

    for (int i = 1; i <= 100; ++i)
        list.push_back(i);

    for (int i = 1; i <= 100; ++i)
        assert(list.pop_front() == i);

    assert(list.empty());

    std::print("integration test passed\n");
}

int main()
{
    test_empty();
    test_show();
    test_push_front();
    test_push_back();
    test_pop_front();
    test_pop_back();
    test_get();
    test_destructor();
    test_integration();

    std::print("All list tests passed\n");
}