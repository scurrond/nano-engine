#pragma once 

#define NANO_SOA_EXPAND(...) __VA_ARGS__ 

#define NANO_SOA_GET_MACRO(_1,_2,_3,_4,_5,_6,_7,_8,_9,_10,NAME,...) NAME

#define NANO_SOA_FOR_EACH_1(m, x) m x
#define NANO_SOA_FOR_EACH_2(m, x, ...) m x NANO_SOA_FOR_EACH_1(m, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_3(m, x, ...) m x NANO_SOA_FOR_EACH_2(m, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_4(m, x, ...) m x NANO_SOA_FOR_EACH_3(m, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_5(m, x, ...) m x NANO_SOA_FOR_EACH_4(m, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_6(m, x, ...) m x NANO_SOA_FOR_EACH_5(m, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_7(m, x, ...) m x NANO_SOA_FOR_EACH_6(m, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_8(m, x, ...) m x NANO_SOA_FOR_EACH_7(m, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_9(m, x, ...) m x NANO_SOA_FOR_EACH_8(m, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_10(m, x, ...) m x NANO_SOA_FOR_EACH_9(m, __VA_ARGS__)
#define NANO_SOA_FOR_EACH(m, ...) NANO_SOA_GET_MACRO(__VA_ARGS__, NANO_SOA_FOR_EACH_10, NANO_SOA_FOR_EACH_9, NANO_SOA_FOR_EACH_8, NANO_SOA_FOR_EACH_7, NANO_SOA_FOR_EACH_6, NANO_SOA_FOR_EACH_5, NANO_SOA_FOR_EACH_4, NANO_SOA_FOR_EACH_3, NANO_SOA_FOR_EACH_2, NANO_SOA_FOR_EACH_1)(m, __VA_ARGS__)

#define NANO_SOA_FOR_EACH_LAST_1(m1, m2, x) m2 x
#define NANO_SOA_FOR_EACH_LAST_2(m1, m2, x, ...) m1 x NANO_SOA_FOR_EACH_LAST_1(m1, m2, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_LAST_3(m1, m2, x, ...) m1 x NANO_SOA_FOR_EACH_LAST_2(m1, m2, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_LAST_4(m1, m2, x, ...) m1 x NANO_SOA_FOR_EACH_LAST_3(m1, m2, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_LAST_5(m1, m2, x, ...) m1 x NANO_SOA_FOR_EACH_LAST_4(m1, m2, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_LAST_6(m1, m2, x, ...) m1 x NANO_SOA_FOR_EACH_LAST_5(m1, m2, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_LAST_7(m1, m2, x, ...) m1 x NANO_SOA_FOR_EACH_LAST_6(m1, m2, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_LAST_8(m1, m2, x, ...) m1 x NANO_SOA_FOR_EACH_LAST_7(m1, m2, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_LAST_9(m1, m2, x, ...) m1 x NANO_SOA_FOR_EACH_LAST_8(m1, m2, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_LAST_10(m1, m2, x, ...) m1 x NANO_SOA_FOR_EACH_LAST_9(m1, m2, __VA_ARGS__)
#define NANO_SOA_FOR_EACH_LAST(m1, m2, ...) NANO_SOA_GET_MACRO(__VA_ARGS__, NANO_SOA_FOR_EACH_LAST_10, NANO_SOA_FOR_EACH_LAST_9, NANO_SOA_FOR_EACH_LAST_8, NANO_SOA_FOR_EACH_LAST_7, NANO_SOA_FOR_EACH_LAST_6, NANO_SOA_FOR_EACH_LAST_5, NANO_SOA_FOR_EACH_LAST_4, NANO_SOA_FOR_EACH_LAST_3, NANO_SOA_FOR_EACH_LAST_2, NANO_SOA_FOR_EACH_LAST_1)(m1, m2, __VA_ARGS__)

#define NANO_SOA_ARG_LIST_ITEM(name, type) type name,
#define NANO_SOA_ARG_LIST_LAST(name, type) type name
#define NANO_SOA_ARG_LIST(...) NANO_SOA_FOR_EACH_LAST(NANO_SOA_ARG_LIST_ITEM, NANO_SOA_ARG_LIST_LAST, __VA_ARGS__)

#define NANO_SOA_TYPE_LIST_ITEM(name, type) type,
#define NANO_SOA_TYPE_LIST_LAST(name, type) type
#define NANO_SOA_TYPE_LIST(...) NANO_SOA_FOR_EACH_LAST(NANO_SOA_TYPE_LIST_ITEM, NANO_SOA_TYPE_LIST_LAST, __VA_ARGS__)

#define NANO_SOA_NAME_LIST_ITEM(name, type) name,
#define NANO_SOA_NAME_LIST_LAST(name, type) name
#define NANO_SOA_NAME_LIST(...) NANO_SOA_FOR_EACH_LAST(NANO_SOA_NAME_LIST_ITEM, NANO_SOA_NAME_LIST_LAST, __VA_ARGS__)

#define NANO_SOA_FIELD(name, type) std::vector<type> m_##name;
#define NANO_SOA_FIELD_NANO_SOA_ARG(name, type) type name,
#define NANO_SOA_FIELD_CLEAR(name, type) m_##name.clear();
#define NANO_SOA_FIELD_PUSH(name, type) m_##name.push_back(name);
#define NANO_SOA_FIELD_EMPLACE(name, type) m_##name.emplace_back(name);
#define NANO_SOA_FIELD_INSERT(name, type) m_##name[index] = name;
#define NANO_SOA_FIELD_POP(name, type) m_##name.pop_back();
#define NANO_SOA_FIELD_SWAP(name, type) std::iter_swap(m_##name.begin() + from, m_##name.begin() + to);
#define NANO_SOA_FIELD_READ(name, type) auto read_##name() const -> const std::vector<type>& { return m_##name; }
#define NANO_SOA_FIELD_READ_INDEX(name, type) auto read_##name(size_t index) const -> type { return m_##name[index]; }

#define NANO_SOA_TABLE_ITEM_NANO_SOA_FIELD(name, type) type name;
#define NANO_SOA_TABLE_ITEM(...) struct Item { NANO_SOA_FOR_EACH(NANO_SOA_TABLE_ITEM_NANO_SOA_FIELD, __VA_ARGS__) };
#define NANO_SOA_TABLE_ITEM_CONSTRUCTOR_ITEM(name, type) .name = m_##name.at(index),
#define NANO_SOA_TABLE_ITEM_CONSTRUCTOR_LAST(name, type) .name = m_##name.at(index)
#define NANO_SOA_TABLE_ITEM_CONSTRUCTOR(...) Item { NANO_SOA_FOR_EACH_LAST(NANO_SOA_TABLE_ITEM_CONSTRUCTOR_ITEM, NANO_SOA_TABLE_ITEM_CONSTRUCTOR_LAST, __VA_ARGS__) };

#define NANO_SOA_TABLE_MEMBERS(...)                                 \
    size_t m_total = 0;                                    \
    NANO_SOA_FOR_EACH(NANO_SOA_FIELD, __VA_ARGS__)                           \

#define NANO_SOA_TABLE_READ(...)                                    \
    NANO_SOA_FOR_EACH(NANO_SOA_FIELD_READ,  __VA_ARGS__)                     \
    NANO_SOA_FOR_EACH(NANO_SOA_FIELD_READ_INDEX, __VA_ARGS__)                \
    auto total() const -> size_t                           \
    {                                                      \
        return m_total;                                    \
    }                                                      \

#define NANO_SOA_TABLE_CLEAR(custom, ...)                           \
    void clear()                                           \
    {                                                      \
        NANO_SOA_EXPAND(custom)                                     \
        m_total = 0;                                       \
        NANO_SOA_FOR_EACH(NANO_SOA_FIELD_CLEAR, __VA_ARGS__)                 \
    }                                                      \

#define NANO_SOA_TABLE_GET(...)                                              \
    NANO_SOA_TABLE_ITEM(__VA_ARGS__)                                         \
    auto get_item(size_t index) const -> Item                       \
    {                                                               \
        return NANO_SOA_TABLE_ITEM_CONSTRUCTOR(                              \
            __VA_ARGS__                                             \
        )                                                           \
    }                                                               \
    auto try_get_item(size_t index) const -> std::optional<Item>    \
    {                                                               \
        return has(index)                                           \
            ? std::make_optional(get_item(index))                   \
            : std::nullopt;                                         \
    }  

#define NANO_SOA_TABLE_SWAP(...)                                    \
    bool swap(size_t from, size_t to)                      \
    {                                                      \
        if (from == to && !has(from) || !has(to))          \
            return false;                                  \
        NANO_SOA_FOR_EACH(                                          \
            NANO_SOA_FIELD_SWAP,                                    \
            __VA_ARGS__                                    \
        )                                                  \
        return true;                                       \
    }                                                      \

#define NANO_SOA_SPARSE_TABLE(name, ...)                                \
    class name                                                 \
    {                                                          \
        NANO_SOA_TABLE_MEMBERS(                                         \
            (free, size_t),                                    \
            (status, bool),                                    \
            __VA_ARGS__                                        \
        )                                                      \
        public:                                                \
        bool has(size_t index) const                           \
        {                                                      \
            return index < m_total && m_status[index] == true; \
        }                                                      \
        NANO_SOA_TABLE_READ(                                            \
            (free, size_t),                                    \
            (status, bool),                                    \
            __VA_ARGS__                                        \
        )                                                      \
        NANO_SOA_TABLE_GET(                                             \
            (status, bool),                                    \
            __VA_ARGS__                                        \
        )                                                      \
        NANO_SOA_TABLE_SWAP(                                            \
            (status, bool),                                    \
            __VA_ARGS__                                        \
        )                                                      \
        NANO_SOA_TABLE_CLEAR(                                           \
            NANO_SOA_FIELD_CLEAR(free, size_t),                         \
            (status, bool),                                    \
            __VA_ARGS__                                        \
        )                                                      \
        bool remove(size_t index)                              \
        {                                                      \
            if (!has(index)) return false;                     \
            m_free.push_back(index);                           \
            m_status[index] = false;                           \
            return true;                                       \
        }                                                      \
        auto add(NANO_SOA_ARG_LIST(__VA_ARGS__)) -> size_t              \
        {                                                      \
            size_t index = m_total;                            \
            bool status = true;                                \
            if (m_free.size() > 0)                             \
            {                                                  \
                index = m_free.back();                         \
                NANO_SOA_FOR_EACH(                                      \
                    NANO_SOA_FIELD_INSERT,                              \
                    (status, bool),                            \
                    __VA_ARGS__                                \
                )                                              \
                m_free.pop_back();                             \
            }                                                  \
            else                                               \
            {                                                  \
                NANO_SOA_FOR_EACH(                                      \
                    NANO_SOA_FIELD_EMPLACE,                             \
                    (status, bool),                            \
                    __VA_ARGS__                                \
                )                                              \
                m_total++;                                     \
            }                                                  \
            return index;                                      \
        }                                                      \
    };

#define NANO_SOA_DENSE_TABLE(name, ...)                                 \
    class name                                                 \
    {                                                          \
        size_t m_end = 0;                                      \
        NANO_SOA_TABLE_MEMBERS(__VA_ARGS__)                             \
        public:                                                \
        auto end(size_t index) const -> size_t                 \
        {                                                      \
            return index < m_end;                              \
        }                                                      \
        bool has(size_t index) const                           \
        {                                                      \
            return index < m_end;                              \
        }                                                      \
        NANO_SOA_TABLE_READ(__VA_ARGS__)                                \
        NANO_SOA_TABLE_GET(__VA_ARGS__)                                 \
        NANO_SOA_TABLE_SWAP(__VA_ARGS__)                                \
        NANO_SOA_TABLE_CLEAR(m_end = 0;, __VA_ARGS__)                   \
        auto remove(size_t index) -> size_t                    \
        {                                                      \
            if (has(index))                                    \
            {                                                  \
                m_end--;                                       \
                size_t from = index;                           \
                size_t to = m_end;                             \
                if (from != to)                                \
                {                                              \
                    NANO_SOA_FOR_EACH(NANO_SOA_FIELD_SWAP, __VA_ARGS__)          \
                    return true;                               \
                }                                              \
            }                                                  \
            return false;                                      \
        }                                                      \
        auto add(NANO_SOA_ARG_LIST(__VA_ARGS__)) -> size_t              \
        {                                                      \
            size_t index = m_end;                              \
            if (index < m_total)                               \
            {                                                  \
                NANO_SOA_FOR_EACH(NANO_SOA_FIELD_INSERT, __VA_ARGS__)            \
            }                                                  \
            else                                               \
            {                                                  \
                NANO_SOA_FOR_EACH(NANO_SOA_FIELD_EMPLACE, __VA_ARGS__)           \
                m_total++;                                     \
            }                                                  \
            m_end++;                                           \
            return index;                                      \
        }                                                      \
    };