#pragma once

#include <cstddef>
#include <cstring>

class String {
private:
    static constexpr std::size_t SSO_SIZE = 16;

public:
    String() : m_size(0), m_isSSO(true) {
        m_sso[0] = '\0';
    }

    explicit String(const char* cstr) { // in C++, string literal is const char* 
        m_size = std::strlen( cstr); // does not count '\0'

        if (m_size <= SSO_SIZE) {
            m_isSSO = true;
            std::memcpy(m_sso, cstr, m_size + 1);
            // std::copy(cstr, cstr + m_size + 1, m_sso);
        }
        else {
            m_data = new char[m_size + 1]; // init array with new * returns pointer
            std::memcpy(m_data, cstr, m_size + 1);
        }
    }

    String (const String& rhs) {
        if (rhs.m_isSSO) {
            std::memcpy(m_sso, rhs.m_sso, rhs.m_size + 1);
        }
        else {
            m_data = new char[rhs.m_size + 1];
            std::memcpy(m_data, rhs.m_data, rhs.m_size + 1);
        }

        m_size = rhs.m_size;
        m_isSSO = rhs.m_isSSO;

    }

    String (String&& rhs) {
        if (rhs.m_isSSO) { // copy
            std::memcpy(m_sso, rhs.m_sso, rhs.m_size + 1);
        }
        else {
            m_data = rhs.m_data;
            rhs.m_data = nullptr;
        }
        m_size = rhs.m_size;
        m_isSSO = rhs.m_isSSO;

        rhs.m_size = 0;
        rhs.m_isSSO = true;
        rhs.m_sso[0] = '\0';
    }
    
    String& operator=(const String& rhs) {
        if (&rhs == this) return *this;
        
        if (rhs.m_isSSO) {
            std::memcpy(m_sso, rhs.m_sso, rhs.m_size + 1);
        }
        else {
            delete[] m_data; // the size might change
            m_data = new char[m_size + 1]; // init array with new * returns pointer
            std::memcpy(m_data, rhs.m_data, rhs.m_size + 1);
        }
        
        m_isSSO = rhs.m_isSSO;
        m_size = rhs.m_size;

        return *this;
    }
    
    String& operator=(String&& rhs) {
        if (&rhs == this) return *this;

        m_isSSO = rhs.m_isSSO;
        m_size = rhs.m_size;
        if (m_isSSO) { // copy
            std::memcpy(m_sso, rhs.m_sso, m_size + 1);
        }
        else {
            delete[] m_data;
            m_data = rhs.m_data;
            rhs.m_data = nullptr;
        }

        rhs.m_isSSO = true;
        rhs.m_sso[0] = '\0';
        rhs.m_size = 0;

        return *this;
    }
    
    ~String() {
        if (!m_isSSO) {
            delete[] m_data;
        }
    }

    bool operator==(String rhs) const {
        if (m_isSSO) return strcmp(m_sso, rhs.c_str());
        else return strcmp(m_data, rhs.c_str());
    }

    bool operator==(const char* rhs) const {
        if (m_isSSO) return strcmp(m_sso, rhs);
        else return strcmp(m_data, rhs);
    }

    char* c_str() {
        if (m_isSSO) return m_sso;
        else return m_data;
    }

private:
    std::size_t m_size;
    bool m_isSSO = false;

    union {
        char m_sso[SSO_SIZE]; // stack allocate
        char* m_data = nullptr; // dynamic allocate
    };
};
