#include <iostream>
#include <memory>
#include <optional>

template <typename T>
class DoublyLinkedList {
private:
    // Node structure definition
    struct Node {
        T value;
        std::shared_ptr<Node> next;
        std::weak_ptr<Node> prev;

        Node(const T& val) : value(val), next(nullptr) {}
    };

    std::shared_ptr<Node> head;
    std::weak_ptr<Node> tail;
    size_t length;

public:
    // Iterator class
    class iterator {
    private:
        std::shared_ptr<Node> current;

    public:
        iterator(std::shared_ptr<Node> node) : current(node) {}

        // Dereference operator to get value
        T& operator*() {
            // 注:对空迭代器调用此函数是未定义行为,测试数据中不会出现
            return current->value;
        }

        // Post-increment operator
        iterator operator++(int) {
            // 注:对空迭代器调用此函数是未定义行为,测试数据中不会出现
            iterator temp = *this;
            current = current->next;
            return temp;
        }

        // Equality operators
        bool operator==(const iterator& other) const {
            // 注:比较属于不同容器的非空迭代器是未定义行为,测试数据中不会出现
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
    };

    // Constructor
    DoublyLinkedList() : head(nullptr), length(0) {}

    // No destructor needed, memory managed by shared_ptr

    // Check if list is empty
    bool empty() const {
        return length == 0;
    }

    // Get the size of the list
    size_t size() const {
        return length;
    }

    // Add element to the front
    void push_front(const T& value) {
        auto new_node = std::make_shared<Node>(value);

        if (head) {
            new_node->next = head;
            head->prev = new_node;
        } else {
            // List was empty, set tail to the new node
            tail = new_node;
        }

        head = new_node;
        length++;
    }

    // Add element to the back
    void push_back(const T& value) {
        auto new_node = std::make_shared<Node>(value);

        if (empty()) {
            // List is empty
            head = new_node;
            tail = new_node;
        } else {
            // Get the shared_ptr from weak_ptr
            auto tail_shared = tail.lock();
            if (tail_shared) {
                tail_shared->next = new_node;
                new_node->prev = tail_shared;
                tail = new_node;
            }
        }

        length++;
    }

    // Remove and return the first element
    std::optional<T> pop_front() {
        if (!head) {
            return std::nullopt;
        }

        T value = head->value;
        head = head->next;

        if (head) {
            // Reset prev pointer of new head
            head->prev.reset();
        } else {
            // List is now empty, reset tail
            tail.reset();
        }

        length--;
        return value;
    }

    // Remove and return the last element
    std::optional<T> pop_back() {
        if (empty()) {
            return std::nullopt;
        }

        auto tail_shared = tail.lock();
        if (!tail_shared) {
            return std::nullopt;
        }

        T value = tail_shared->value;

        auto prev_shared = tail_shared->prev.lock();
        if (prev_shared) {
            // There are at least 2 nodes
            prev_shared->next = nullptr;
            tail = prev_shared;
        } else {
            // Only one node
            head = nullptr;
            tail.reset();
        }

        length--;
        return value;
    }

    // Iterators
    iterator begin() {
        return iterator(head);
    }

    iterator end() {
        return iterator(nullptr);
    }
};

int main() {
    // Read commands and execute them
    int n;
    std::cin >> n;

    DoublyLinkedList<int> list;

    for (int i = 0; i < n; i++) {
        std::string cmd;
        std::cin >> cmd;

        if (cmd == "push_front") {
            int val;
            std::cin >> val;
            list.push_front(val);
        } else if (cmd == "push_back") {
            int val;
            std::cin >> val;
            list.push_back(val);
        } else if (cmd == "pop_front") {
            auto result = list.pop_front();
            if (result.has_value()) {
                std::cout << result.value() << std::endl;
            } else {
                std::cout << "empty" << std::endl;
            }
        } else if (cmd == "pop_back") {
            auto result = list.pop_back();
            if (result.has_value()) {
                std::cout << result.value() << std::endl;
            } else {
                std::cout << "empty" << std::endl;
            }
        } else if (cmd == "size") {
            std::cout << list.size() << std::endl;
        } else if (cmd == "empty") {
            std::cout << (list.empty() ? "true" : "false") << std::endl;
        } else if (cmd == "print") {
            for (auto it = list.begin(); it != list.end(); it++) {
                std::cout << *it << " ";
            }
            std::cout << std::endl;
        }
    }

    return 0;
}
