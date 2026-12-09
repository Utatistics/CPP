#pragma once

#include <iostream>
#include <vector>
#include <set>

template <typename K, typename V, typename Hash = std::hash<K>>
class HashMap {

static constexpr std::size_t INITIAL_BUCKET_COUNT = 16;
static constexpr double LOAD_FACTOR = 0.75;

    struct Node {
        K key;
        V value;
        Node* ptr;
    };

public:
    HashMap() 
    : m_bucketCnt(INITIAL_BUCKET_COUNT),
      m_nodeCnt(0),
      m_bucket(INITIAL_BUCKET_COUNT, nullptr)   
    {};
    
    ~HashMap() {
        clear();
    }

    HashMap(const HashMap& rhs) 
    : m_bucketCnt(rhs.m_bucketCnt),
      m_nodeCnt(rhs.m_nodeCnt),
      m_bucket(rhs.m_bucket),
      m_keys(rhs.m_keys)
    {};

    HashMap<K, V, Hash>& operator=(const HashMap& rhs) {
        if (&rhs == this) {
            return *this;
        }

        m_bucketCnt = rhs.m_bucketCnt;
        m_nodeCnt = rhs.m_nodeCnt;
        m_bucket = rhs.m_bucket;
        m_keys = rhs.m_keys;

        return *this;
    }

    void insert(K key, V value) {        
        if (m_keys.count(key) != 0) { // does not change node counts
            auto* node = m_bucket[hashGenerator(key)];
            while(node->key != key) {
                node = node->ptr;
            }
            node->value = value;
            return;
        }
            
        if (static_cast<double>(m_bucketCnt + 1) > m_bucketCnt * LOAD_FACTOR) { // resize
            m_bucketCnt *= 2;
            m_bucket.resize(m_bucketCnt);

            // rehash
            std::vector<Node*> bucket(m_bucketCnt, nullptr);
            for (Node* node : m_bucket) {
                while(node->ptr) {
                    bucket[hashGenerator(node->key)] = node; // // calculates with new bucket count
                }
            }
            m_bucket = std::move(bucket);
        }

        auto head = m_bucket[hashGenerator(key)];
        
        m_bucket[hashGenerator(key)] = new Node{key, value, head};
        m_keys.insert(key);
        ++m_nodeCnt;
    }

    bool erase (K key) {
        if (m_keys.count(key) == 0) {
            return false;
        }

        auto* node = m_bucket[hashGenerator(key)];
        
        if (node->key == key) {
            m_bucket[hashGenerator(key)] = node->ptr;
        }
        else {
            while (node->key != key) {
                if (node->ptr->key == key) {
                    node->ptr = node->ptr->ptr;
                }
                node = node->ptr;
            }
        }

        m_keys.erase(key);
        return true;
    }

    void clear() {
        for (auto*& node : m_bucket) {
            auto* current = node;

            while (current) {
                auto* next = current->ptr;
                delete current;
                current = next;
            }
            node->ptr = nullptr; // bucket is empty.
        }
    }

    V get(K key) {
        if (m_keys.count(key) == 0) {
            throw std::invalid_argument("Key does not exist.");
        }

        auto i = hashGenerator(key);
        auto node = m_bucket[i];

        while(node->key == key) {
            node = node->ptr;
        }

        return node->value;

    }

    std::size_t size() {
        return m_nodeCnt;
    }

    bool contains(K k) {
        return m_keys.count(k) > 0;
    }

private:
    std::size_t hashGenerator(K key) {
        return Hash{}(key) % m_bucketCnt;
    }

private:
    std::size_t m_bucketCnt;
    std::size_t m_nodeCnt;
    
    std::vector<Node*> m_bucket;
    std::set<K> m_keys;
};