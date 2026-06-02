#include <cmath>
#include <functional>
#include <iostream>
#include <type_traits>
#include <vector>

template <typename KeyType, typename ValueType>
class OpenIndexingHashTable {
   private:
    struct Node {
        KeyType key{};
        ValueType value{};
        bool occupied = false;
        bool deleted = false;
    };

    std::vector<Node> table_;
    size_t size_;
    size_t capacity_;
    size_t hash(KeyType key) const;
    size_t probe(size_t location, KeyType key);

   public:
    OpenIndexingHashTable();
    OpenIndexingHashTable(size_t capacity);
    void insert(KeyType key, ValueType value);
    bool contains(KeyType key);
    bool erase(KeyType key);
    ValueType at(KeyType key);
    void print();
    size_t size() { return size_; }
    size_t capacity() { return capacity_; }
    bool empty() { return size_ == 0; }
    void clear() {
        table_.clear();
        size_ = 0;
    }
};

template <typename KeyType, typename ValueType>
OpenIndexingHashTable<KeyType, ValueType>::OpenIndexingHashTable() {
    capacity_ = 1000;
    table_.resize(capacity_);
    size_ = 0;
}

template <typename KeyType, typename ValueType>
OpenIndexingHashTable<KeyType, ValueType>::OpenIndexingHashTable(
    size_t capacity) {
    capacity_ = capacity;
    table_.resize(capacity_);
    size_ = 0;
}
template <typename KeyType, typename ValueType>
size_t OpenIndexingHashTable<KeyType, ValueType>::hash(KeyType key) const {
    if constexpr (std::is_convertible_v<int, KeyType>) {
        int result = 0;

        size_t num_bytes = sizeof(key);
        int p = 97;
        for (int i = 0; i < num_bytes; i++) {
            int piece = ((key >> i) & 1) * std::pow(p, i);
            result += piece;
        }
        return static_cast<size_t>((int)result % capacity_);
    } else
        return static_cast<size_t>(std::hash<KeyType>{}(key) % capacity_);
}

template <typename KeyType, typename ValueType>
void OpenIndexingHashTable<KeyType, ValueType>::insert(KeyType key,
                                                       ValueType value) {
    size_t location = hash(key);
    location = probe(location, key);
    if (location == capacity_) {
        return;
    }
    if (!table_[location].occupied) {
        size_++;
    }
    table_[location] = Node{key, value, true};
}

template <typename KeyType, typename ValueType>
size_t OpenIndexingHashTable<KeyType, ValueType>::probe(size_t location,
                                                        KeyType target) {
    size_t current_location = location;
    do {
        if (!table_[current_location].occupied) return current_location;
        if (table_[current_location].key == target) return current_location;
        current_location = (current_location + 1) % capacity_;

    } while (current_location != location);
    return capacity_;
}

template <typename KeyType, typename ValueType>
bool OpenIndexingHashTable<KeyType, ValueType>::contains(KeyType key) {
    if (size_ == 0) return false;
    size_t index = hash(key);
    size_t start = index;
    do {
        if (!table_[index].occupied) {
        } else if (table_[index].key == key)
            return true;
        index = (index + 1) % capacity_;

    } while (index != start);

    return false;
}

template <typename KeyType, typename ValueType>
void OpenIndexingHashTable<KeyType, ValueType>::print() {
    for (Node& a : table_) {
        if (a.occupied)
            std::cout << "KEY: " << a.key << " VALUE: " << a.value << std::endl;
    }
}

template <typename KeyType, typename ValueType>
bool OpenIndexingHashTable<KeyType, ValueType>::erase(KeyType key) {
    size_t location = hash(key);
    int current_location = location;

    do {
        if (table_[current_location].key == key) {
            table_[current_location].deleted = true;
            table_[current_location].occupied = false;
            size_ -= 1;
            return true;
        }
        current_location = probe(current_location, key);
    } while (current_location != location);

    return false;
}
template <typename KeyType, typename ValueType>
ValueType OpenIndexingHashTable<KeyType, ValueType>::at(KeyType key) {
    size_t location = hash(key);
    int current_location = location;

    do {
        if (table_[current_location].key == key) {
            if (table_[current_location].deleted)
                throw std::runtime_error("tried to access a deleted element");
            return table_[current_location].value;
        }
        current_location = probe(current_location, key);
    } while (current_location != location);

    throw std::out_of_range("tried to access a deleted element");

    return ValueType{};
}
