#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <vector>
#include <memory>
#include <set>

class pylist {
private:
    // Forward declaration of variant-like element type
    struct Element;

    struct ListData {
        std::vector<std::shared_ptr<Element>> elements;
    };

    // Element can be either an int or a pylist
    struct Element {
        enum Type { INT, LIST } type;
        int int_val;
        std::shared_ptr<ListData> list_val;

        Element(int v) : type(INT), int_val(v), list_val(nullptr) {}
        Element(const std::shared_ptr<ListData>& v) : type(LIST), int_val(0), list_val(v) {}
    };

    std::shared_ptr<ListData> data;

public:
    pylist() : data(std::make_shared<ListData>()) {}

    // Append an int
    void append(int x) {
        data->elements.push_back(std::make_shared<Element>(x));
    }

    // Append a pylist
    void append(const pylist &x) {
        data->elements.push_back(std::make_shared<Element>(x.data));
    }

    // Pop the last element and return it
    pylist pop() {
        if (data->elements.empty()) {
            return pylist();
        }
        auto last = data->elements.back();
        data->elements.pop_back();

        if (last->type == Element::INT) {
            pylist result;
            result.append(last->int_val);
            return result;
        } else {
            pylist result;
            result.data = last->list_val;
            return result;
        }
    }

    // Index operator - returns a proxy that can act as both int and pylist
    class ElementProxy {
    private:
        std::shared_ptr<Element> elem_ptr;

    public:
        ElementProxy(std::shared_ptr<Element> ptr) : elem_ptr(ptr) {}

        // Conversion to int
        operator int() const {
            if (elem_ptr->type == Element::INT) {
                return elem_ptr->int_val;
            }
            return 0;
        }

        // Assignment from int
        ElementProxy& operator=(int value) {
            elem_ptr->type = Element::INT;
            elem_ptr->int_val = value;
            elem_ptr->list_val = nullptr;
            return *this;
        }

        // Assignment from pylist
        ElementProxy& operator=(const pylist& value) {
            elem_ptr->type = Element::LIST;
            elem_ptr->list_val = value.data;  // Share the data!
            return *this;
        }

        // Assignment from ElementProxy
        ElementProxy& operator=(const ElementProxy& other) {
            if (other.elem_ptr->type == Element::INT) {
                *this = other.elem_ptr->int_val;
            } else {
                elem_ptr->type = Element::LIST;
                elem_ptr->list_val = other.elem_ptr->list_val;  // Share the data!
            }
            return *this;
        }

        // For chaining []
        ElementProxy operator[](size_t i) {
            if (elem_ptr->type == Element::LIST) {
                return ElementProxy(elem_ptr->list_val->elements[i]);
            }
            static auto dummy = std::make_shared<Element>(0);
            return ElementProxy(dummy);
        }

        // Append methods for when proxy refers to a pylist
        void append(int x) {
            if (elem_ptr->type == Element::LIST) {
                elem_ptr->list_val->elements.push_back(std::make_shared<Element>(x));
            }
        }

        void append(const pylist& x) {
            if (elem_ptr->type == Element::LIST) {
                elem_ptr->list_val->elements.push_back(std::make_shared<Element>(x.data));
            }
        }

        // Pop method for when proxy refers to a pylist
        pylist pop() {
            if (elem_ptr->type == Element::LIST && !elem_ptr->list_val->elements.empty()) {
                auto last = elem_ptr->list_val->elements.back();
                elem_ptr->list_val->elements.pop_back();

                if (last->type == Element::INT) {
                    pylist result;
                    result.append(last->int_val);
                    return result;
                } else {
                    pylist result;
                    result.data = last->list_val;
                    return result;
                }
            }
            return pylist();
        }

        // Stream output
        friend std::ostream& operator<<(std::ostream& os, const ElementProxy& proxy) {
            if (proxy.elem_ptr->type == Element::INT) {
                os << proxy.elem_ptr->int_val;
            } else {
                pylist temp;
                temp.data = proxy.elem_ptr->list_val;
                os << temp;
            }
            return os;
        }

        // Arithmetic operations
        int operator+(int other) const {
            return int(*this) + other;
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
    };

    ElementProxy operator[](size_t i) {
        return ElementProxy(data->elements[i]);
    }

    // Conversion to int (when pylist holds a single int value)
    operator int() const {
        if (data->elements.size() == 1 && data->elements[0]->type == Element::INT) {
            return data->elements[0]->int_val;
        }
        return 0;
    }

    // Helper function for printing with circular reference detection
    void print_helper(std::ostream &os, std::set<const ListData*> &visited) const {
        // Check if this list is already being printed (circular reference)
        if (visited.find(data.get()) != visited.end()) {
            os << "[...]";
            return;
        }

        visited.insert(data.get());
        os << "[";
        for (size_t i = 0; i < data->elements.size(); i++) {
            if (i > 0) os << ", ";

            if (data->elements[i]->type == Element::INT) {
                os << data->elements[i]->int_val;
            } else {
                pylist temp;
                temp.data = data->elements[i]->list_val;
                temp.print_helper(os, visited);
            }
        }
        os << "]";
        visited.erase(data.get());
    }

    friend std::ostream &operator<<(std::ostream &os, const pylist &ls) {
        std::set<const ListData*> visited;
        ls.print_helper(os, visited);
        return os;
    }
};

// Operators for ElementProxy on the left
inline int operator+(int a, const pylist::ElementProxy& b) {
    return a + int(b);
}

inline int operator*(int a, const pylist::ElementProxy& b) {
    return a * int(b);
}

// Operators for pylist
inline int operator+(int a, const pylist& b) {
    return a + int(b);
}

inline int operator*(int a, const pylist& b) {
    return a * int(b);
}

#endif //PYLIST_H
