#include <cassert>
#include <iostream>
#include <stdexcept>

#include "template.hpp"

int main() {
    {
        std::cout << " 1. Default constructor" << std::endl;
        OpenIndexingHashTable<int, std::string> table;
        assert(!table.contains(1));
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        std::cout << " 2. Constructor with capacity" << std::endl;
        OpenIndexingHashTable<int, std::string> table(10);
        assert(!table.contains(42));
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        std::cout << " 3. Insert and contains" << std::endl;
        OpenIndexingHashTable<int, std::string> table(5);
        table.insert(1, "one");
        table.insert(2, "two");

        assert(table.contains(1));
        assert(table.contains(2));
        assert(!table.contains(3));
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        std::cout << " 4. Insert duplicate key (should update value)"
                  << std::endl;
        OpenIndexingHashTable<int, std::string> table(5);
        table.insert(1, "one");
        table.insert(1, "uno");

        assert(table.contains(1));
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        std::cout << " 5. erase existing key" << std::endl;
        OpenIndexingHashTable<int, std::string> table(5);
        table.insert(10, "ten");
        assert(table.contains(10));

        bool erased = table.erase(10);
        assert(erased);
        assert(!table.contains(10));
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        std::cout << " 6. erase non-existing key" << std::endl;
        OpenIndexingHashTable<int, std::string> table(5);
        bool erased = table.erase(99);
        assert(!erased);
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        std::cout << " 7. Stress test with wrap-around probing" << std::endl;
        OpenIndexingHashTable<int, int> table(3);
        table.insert(1, 100);
        table.insert(4, 400);
        table.insert(7, 700);

        assert(table.contains(1));
        assert(table.contains(4));
        assert(table.contains(7));
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        std::cout << " 8. erase with collisions" << std::endl;
        OpenIndexingHashTable<int, int> table(3);
        table.insert(1, 100);
        table.insert(4, 400);
        table.insert(7, 700);

        assert(table.erase(4));
        assert(!table.contains(4));
        assert(table.contains(1));
        assert(table.contains(7));
        assert(table.at(7) == 700);
        std::cout << "\t\tPassed" << std::endl;
    }


    {
        OpenIndexingHashTable<int, std::string> table(10);
        std::cout << " 9. Test size(), capacity(), empty()" << std::endl;

        assert(table.empty());
        assert(table.size() == 0);
        assert(table.capacity() == 10);

        table.insert(100, "hundred");
        assert(!table.empty());
        std::cout << table.size() << std::endl;
        assert(table.size() == 1);
        assert(table.capacity() == 10);

        table.insert(200, "two hundred");
        assert(table.size() == 2);

        table.erase(100);
        assert(table.size() == 1);
        assert(!table.empty());

        table.erase(200);
        assert(table.size() == 0);
        assert(table.empty());

        table.insert(50, "fifty");
        assert(table.size() == 1);
        assert(!table.empty());
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        OpenIndexingHashTable<int, std::string> table(7);
        table.insert(1, "one");
        table.insert(2, "two");
        table.insert(3, "three");
        std::cout << " 10. Test at() for existing keys" << std::endl;

        assert(table.at(1) == "one");
        assert(table.at(2) == "two");
        assert(table.at(3) == "three");

        table.insert(2, "deuce");
        assert(table.at(2) == "deuce");
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        OpenIndexingHashTable<int, std::string> table(5);
        std::cout << " 11. Test at() for non-existing key (should throw)"
                  << std::endl;

        table.insert(10, "ten");
        table.insert(20, "twenty");

        try {
            table.at(99);
            assert(false);
        } catch (const std::out_of_range& e) {
            assert(true);
        } catch (...) {
            assert(false);
        }

        table.insert(30, "thirty");
        table.erase(30);
        try {
            table.at(30);
            assert(false);
        } catch (const std::runtime_error& e) {
            assert(true);
        } catch (...) {
            assert(false);
        }
        std::cout << "\t\tPassed" << std::endl;
    }

    {
        OpenIndexingHashTable<int, std::string> table(10);
        std::cout << " 12. Test clear()" << std::endl;

        table.insert(1, "apple");
        table.insert(2, "banana");
        table.insert(11, "cherry");  

        assert(table.size() == 3);
        assert(!table.empty());
        assert(table.contains(1));
        assert(table.contains(2));
        assert(table.contains(11));

        table.clear();

        assert(table.size() == 0);
        assert(table.empty());
        assert(!table.contains(1));
        assert(!table.contains(2));
        assert(!table.contains(11));
        assert(table.capacity() == 10); 
        std::cout << "\t\tPassed" << std::endl;
    }

    std::cout << "We passed all tests" << std::endl;
    return 0;
}
