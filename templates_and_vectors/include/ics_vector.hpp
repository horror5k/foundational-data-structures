#ifndef ICS_VECTOR_H
#define ICS_VECTOR_H


#include <iosfwd>
#include "vector_exception.hpp"


template <typename T> class Vector {

    private:

        class Iterator {

            private:

                Vector<T>* m_container;
                size_t m_index;

            public:

                Iterator() noexcept :
                    m_container(nullptr), m_index(0) {}

                Iterator(Vector<T>* container, size_t index) noexcept :
                    m_container(container), m_index(index) {}


                Iterator& operator++() {
                    if (m_container == nullptr || m_index >= m_container->m_size) {
                        throw VectorException("out of bounds");
                    }
                    ++m_index;
                    return *this;
                }

                Iterator operator++(int) {
                    Iterator temp = *this;
                    ++(*this);
                    return temp;
                }

                Iterator& operator--() {
                    if (m_container == nullptr || m_index == 0) {
                        throw VectorException("out of bounds");
                    }
                    --m_index;
                    return *this;
                }
                
                Iterator operator--(int) {
                    Iterator temp = *this;
                    --(*this);
                    return temp;
                }
                
                Iterator& operator+=(size_t offset) {
                    for (size_t i = 0; i < offset; ++i) {
                        ++(*this);
                    }
                    return *this;
                }

                Iterator& operator-=(size_t offset) {
                    for (size_t i = 0; i < offset; ++i) {
                        --(*this);
                    }
                    return *this;
                }

                size_t operator-(const Iterator& other) const {
                    if (m_container != other.m_container) {
                        throw VectorException("iterators point to different containers");
                    }
                
                    if (m_index >= other.m_index) {
                        return m_index - other.m_index;
                    } else {
                        return other.m_index - m_index;
                    }
                }

                Iterator operator-(size_t offset) const {
                    Iterator temp = *this;
                    temp -= offset;
                    return temp;
                }

                bool operator==(const Iterator& other) const noexcept {
                    return m_container == other.m_container && m_index == other.m_index;
                }


                bool operator!=(const Iterator& other) const noexcept {
                    return m_container != other.m_container || m_index != other.m_index;
                }

                T& operator*() const {
                    if (m_container == nullptr || m_index >= m_container->size()) {
                        throw VectorException("out of bounds");
                    }
                    return m_container->data()[m_index];
                }

                T* operator->() const {
                    return &(**this);
                }

                friend Iterator operator+(size_t offset, const Iterator& it) {
                    Iterator temp = it;
                    temp += offset;
                    return temp;
                }
                
                friend Iterator operator+(const Iterator& it, size_t offset) {
                    Iterator temp = it;
                    temp += offset;
                    return temp;
                }
    };

        size_t m_capacity;
        size_t m_size;
        T* m_data;

    public:

        Vector() noexcept : 
            m_capacity(0), m_size(0), m_data(nullptr) {}

        Vector(size_t capacity) : 
            m_capacity(capacity), m_size(0), m_data(nullptr) {
            if (m_capacity > 0) {
                m_data = new T[m_capacity];
                }
            }

        Iterator begin() noexcept {
            return Iterator(this, 0);
        }

        const T* begin() const noexcept {
            if (m_size == 0) {
                return nullptr;
            }
            return m_data;
        }

        bool empty() const noexcept {
            if (m_size == 0) {
                return true;
            }
            return false;
        }

        Iterator end() noexcept {
            return Iterator(this, m_size);
        }

        const T* end() const noexcept {
            if (m_size == 0) {
                return nullptr;
            }
            return m_data + m_size;
        }

        T& front() noexcept {
            return m_data[0];
        }

        const T& front() const noexcept {
            return m_data[0];
        }

        T& back() noexcept {
            return m_data[m_size - 1];
        }

        const T& back() const noexcept {
            return m_data[m_size - 1];
        }

        void push_back(const T& value) {
            if (m_capacity == 0) {
                resize(1);
            }
            else if (m_size == m_capacity) {
                resize(m_capacity * 2);
            }
        
            m_data[m_size] = value;
            ++m_size;
        }

        void push_back(T&& value) {
            if (m_capacity == 0) {
                resize(1);
            }
            else if (m_size == m_capacity) {
                resize(m_capacity * 2);
            }
        
            m_data[m_size] = std::move(value);
            ++m_size;
        }

        void pop_back() {
            if (m_size == 0) {
                throw VectorException("popping from empty");
            }
            m_data[m_size - 1].~T();
            --m_size;
        }

        size_t capacity() const noexcept {
            return m_capacity;
        }

        size_t size() const noexcept {
            return m_size;
        }

        T* data() noexcept {
            return m_data;
        }

        const T* data() const noexcept {
            return m_data;
        }

        void erase(Iterator start, Iterator end) {
            if (start == end) {
                return;
            }

            while (end != this->end()) {
                *start = std::move(*end);
                ++start;
                ++end;
            }
        
            size_t new_size = start - begin();
            resize(new_size);
        }

        void swap_elements(Iterator lhs, Iterator rhs) noexcept {
            T temp = std::move(*lhs);
            *lhs = std::move(*rhs);
            *rhs = std::move(temp);    
        }

        T& operator[](size_t index) noexcept {
            return m_data[index];
        }

        const T& operator[](size_t index) const noexcept {
            return m_data[index];
        }

        bool operator==(const Vector& other) const noexcept {
            if (m_size != other.m_size) {
                return false;
            }
        
            for (size_t i = 0; i < m_size; ++i) {
                if (!(m_data[i] == other.m_data[i])) {
                    return false;
                }
            }
            return true;
        }
            
        bool operator!=(const Vector& other) const noexcept {
            if (m_size != other.m_size) {
                return true;
            }
        
            for (size_t i = 0; i < m_size; ++i) {
                if (!(m_data[i] == other.m_data[i])) {
                    return true;
                }
            }
            return false;
        }

        Vector(const Vector& other)
            : m_capacity(other.m_capacity),
              m_size(other.m_size),
              m_data(nullptr)
        {
            if (m_capacity > 0) {
                m_data = new T[m_capacity];
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = other.m_data[i];
                }
            }
        }


        Vector& operator=(const Vector& other)
        {
            if (this == &other) {
                return *this;
            }
        
            delete[] m_data;
        
            m_capacity = other.m_capacity;
            m_size = other.m_size;
            m_data = nullptr;
        
            if (m_capacity > 0) {
                m_data = new T[m_capacity];
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = other.m_data[i];
                }
            }
        
            return *this;
        }

        T& at(size_t index) {
            if (index >= m_size) {
                throw VectorException("out of bounds");
            }
            return m_data[index];  
        }

        const T& at(size_t index) const {
            if (index >= m_size) {
                throw VectorException("out of bounds");
            }
            return m_data[index];  
        }


        friend std::ostream& operator<<(std::ostream& os, const Vector& vec) {
            for (size_t i = 0; i < vec.m_size; ++i) {
                os << vec.m_data[i] << ' ';
            }
            return os;  
        }


        void resize(size_t new_capacity) {
            if (new_capacity == m_capacity) {
                return;
            }
        
            if (new_capacity == 0) {
                delete[] m_data;
                m_data = nullptr;
                m_capacity = 0;
                m_size = 0;
                return;
            }
        
            T* new_data = new T[new_capacity];
        
            size_t new_size = m_size;
            if (new_size > new_capacity) {
                new_size = new_capacity;
            }
        
            for (size_t i = 0; i < new_size; ++i) {
                new_data[i] = std::move(m_data[i]);
            }
        
            delete[] m_data;
        
            m_data = new_data;
            m_capacity = new_capacity;
            m_size = new_size;
        }


        void clear() noexcept {
            for (size_t i = 0; i < m_size; ++i) {
                m_data[i].~T();
            }
            m_size = 0;
        }

        Vector(Vector&& other) noexcept
            : m_capacity(other.m_capacity),
              m_size(other.m_size),
              m_data(other.m_data) {
        
            other.m_capacity = 0;
            other.m_size = 0;
            other.m_data = nullptr;
        }


        Vector& operator=(Vector&& other) noexcept
        {
            if (this == &other) {
                return *this;
            }
        
            delete[] m_data;
        
            m_capacity = other.m_capacity;
            m_size = other.m_size;
            m_data = other.m_data;
        
            other.m_capacity = 0;
            other.m_size = 0;
            other.m_data = nullptr;
        
            return *this;
        }

        ~Vector() noexcept {
            delete[] m_data;
        }

};


#endif
