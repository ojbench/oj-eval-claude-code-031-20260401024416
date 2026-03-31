#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <vector>
#include <memory>
#include <set>

class pylist {
private:
    struct ListData {
        std::vector<pylist> elements;
    };

    std::shared_ptr<ListData> data;

    // For integer values, we store a single-element list
    bool is_int_value = false;
    int int_value = 0;

public:
    pylist() : data(std::make_shared<ListData>()), is_int_value(false) {}

    // Constructor for integer values
    explicit pylist(int val) : data(nullptr), is_int_value(true), int_value(val) {}

    // Append an int
    void append(int x) {
        if (is_int_value) {
            // Can't append to an int
            return;
        }
        data->elements.push_back(pylist(x));
    }

    // Append a pylist
    void append(const pylist &x) {
        if (is_int_value) {
            // Can't append to an int
            return;
        }
        data->elements.push_back(x);
    }

    // Pop the last element and return it
    pylist pop() {
        if (is_int_value || data->elements.empty()) {
            return pylist();
        }
        pylist result = data->elements.back();
        data->elements.pop_back();
        return result;
    }

    // Index operator
    pylist& operator[](size_t i) {
        if (is_int_value) {
            static pylist dummy;
            return dummy;
        }
        return data->elements[i];
    }

    // Conversion to int
    operator int() const {
        if (is_int_value) {
            return int_value;
        }
        return 0;
    }

    // Assignment operator for int
    pylist& operator=(int val) {
        is_int_value = true;
        int_value = val;
        data = nullptr;
        return *this;
    }

    // Helper function for printing with circular reference detection
    void print_helper(std::ostream &os, std::set<const ListData*> &visited) const {
        if (is_int_value) {
            os << int_value;
            return;
        }

        // Check if this list is already being printed (circular reference)
        if (data && visited.find(data.get()) != visited.end()) {
            os << "[...]";
            return;
        }

        if (data) {
            visited.insert(data.get());
            os << "[";
            for (size_t i = 0; i < data->elements.size(); i++) {
                if (i > 0) os << ", ";
                data->elements[i].print_helper(os, visited);
            }
            os << "]";
            visited.erase(data.get());
        } else {
            os << "[]";
        }
    }

    friend std::ostream &operator<<(std::ostream &os, const pylist &ls) {
        std::set<const ListData*> visited;
        ls.print_helper(os, visited);
        return os;
    }

    // Arithmetic operations for when pylist acts as int
    int operator+(int other) const {
        return int(*this) + other;
    }

    int operator+(const pylist& other) const {
        return int(*this) + int(other);
    }

    int operator-(int other) const {
        return int(*this) - other;
    }

    int operator*(int other) const {
        return int(*this) * other;
    }

    int operator/(int other) const {
        return int(*this) / other;
    }

    int operator%(int other) const {
        return int(*this) % other;
    }

    int operator&(int other) const {
        return int(*this) & other;
    }

    int operator|(int other) const {
        return int(*this) | other;
    }

    int operator^(int other) const {
        return int(*this) ^ other;
    }

    int operator<<(int other) const {
        return int(*this) << other;
    }

    int operator>>(int other) const {
        return int(*this) >> other;
    }

    bool operator<(int other) const {
        return int(*this) < other;
    }

    bool operator>(int other) const {
        return int(*this) > other;
    }

    bool operator<=(int other) const {
        return int(*this) <= other;
    }

    bool operator>=(int other) const {
        return int(*this) >= other;
    }

    bool operator==(int other) const {
        return int(*this) == other;
    }

    bool operator!=(int other) const {
        return int(*this) != other;
    }

    bool operator==(const pylist& other) const {
        if (is_int_value && other.is_int_value) {
            return int_value == other.int_value;
        }
        return false;
    }

    bool operator!=(const pylist& other) const {
        return !(*this == other);
    }

    bool operator<(const pylist& other) const {
        if (is_int_value && other.is_int_value) {
            return int_value < other.int_value;
        }
        return false;
    }

    bool operator>(const pylist& other) const {
        if (is_int_value && other.is_int_value) {
            return int_value > other.int_value;
        }
        return false;
    }

    bool operator<=(const pylist& other) const {
        if (is_int_value && other.is_int_value) {
            return int_value <= other.int_value;
        }
        return false;
    }

    bool operator>=(const pylist& other) const {
        if (is_int_value && other.is_int_value) {
            return int_value >= other.int_value;
        }
        return false;
    }
};

// Operators for pylist
inline int operator+(int a, const pylist& b) {
    return a + int(b);
}

inline int operator-(int a, const pylist& b) {
    return a - int(b);
}

inline int operator*(int a, const pylist& b) {
    return a * int(b);
}

inline int operator/(int a, const pylist& b) {
    return a / int(b);
}

inline int operator%(int a, const pylist& b) {
    return a % int(b);
}

inline int operator&(int a, const pylist& b) {
    return a & int(b);
}

inline int operator|(int a, const pylist& b) {
    return a | int(b);
}

inline int operator^(int a, const pylist& b) {
    return a ^ int(b);
}

inline int operator<<(int a, const pylist& b) {
    return a << int(b);
}

inline int operator>>(int a, const pylist& b) {
    return a >> int(b);
}

inline bool operator<(int a, const pylist& b) {
    return a < int(b);
}

inline bool operator>(int a, const pylist& b) {
    return a > int(b);
}

inline bool operator<=(int a, const pylist& b) {
    return a <= int(b);
}

inline bool operator>=(int a, const pylist& b) {
    return a >= int(b);
}

inline bool operator==(int a, const pylist& b) {
    return a == int(b);
}

inline bool operator!=(int a, const pylist& b) {
    return a != int(b);
}

#endif //PYLIST_H
