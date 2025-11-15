#pragma once 

#include "soa.hpp"

#include "json.hpp"
#include "raylib.h"

#include <algorithm>
#include <array>
#include <bitset>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace nano 
{ 
    namespace utils 
    {
        template <typename T>
        struct DensePool 
        {
            size_t end;
            std::vector<T> items;

            bool has(size_t index);
            auto get(size_t index) -> T&;
            auto add(const T&& item) -> size_t;
            auto remove(size_t index) -> size_t;
            void clear();
            void trim();    
        };

        template <typename T>
        struct SparsePool
        {
            std::vector<T> items;
            std::vector<bool> status;
            std::vector<size_t> free;

            bool has(size_t index);
            auto get(size_t index) -> T&;
            auto add(const T&& item) -> size_t;
            auto remove(size_t index) -> size_t;
            void clear();
        };

        template <typename T>
        struct DoubleBuffer 
        {       
            DensePool<T> back_buffer;
            DensePool<T> front_buffer;

            void swap(); 
            void iter();
            void add(const T&& item);
            auto clear();
        };
    };

    namespace meta 
    {
        template <typename T1, typename T2> 
        struct concat_tuples;
        template <typename... T1s, typename... T2s>
        struct concat_tuples<std::tuple<T1s...>, std::tuple<T2s...>> { using type = std::tuple<T1s..., T2s...>; };

        template <template <typename...> class Container, typename Elements>
        struct spread_tuple;
        template <template <typename...> class Container, typename... Elements>
        struct spread_tuple<Container, std::tuple<Elements...>> { using type = std::tuple<Container<Elements>...>; };

        template <typename T, typename Tuple>
        struct index_of;
        template <typename T, typename... Ts>
        struct index_of<T, std::tuple<T, Ts...>> : std::integral_constant<size_t, 0> {};
        template <typename T, typename U, typename... Ts>
        struct index_of<T, std::tuple<U, Ts...>> : std::integral_constant<size_t, 1 + index_of<std::remove_const_t<T>, std::tuple<Ts...>>::value> {};
        template <typename Tuple, typename... Ts>
        struct index_seq_of { using type = std::index_sequence<index_of<Ts, Tuple>::value...>; };

    };

    namespace events 
    {
        template <typename Args>
        struct Event 
        {
            using Listener = std::function<void(Args)>;
            using Listeners = utils::SparsePool<Listener>;

            static Listeners listeners;

            static auto Subscribe(Listener&& listener) -> size_t;
            static void Unsubscribe(size_t listener);
            static void Emit(Args&& args);
        };
    };

    namespace ecs 
    {
        struct Id { size_t index, version; };
        struct ChildOfComponent { Id parent; size_t index; };
        struct ParentOfComponent { utils::DensePool<Id> children; };

        template <typename T>
        using ComponentPool = utils::DensePool<std::remove_const_t<T>>;
        template <typename T>
        using ComponentRow = std::vector<ComponentPool<T>>;

        template <typename... Ts>
        using Item = std::tuple<std::conditional_t<std::is_same_v<Ts, std::remove_const_t<Id>>, const Id&, Ts>...>;
        template <typename... Ts>
        using Option = std::optional<Item<Ts...>>;

        using Task = std::function<void()>;
        using TaskPool = utils::DensePool<Task>;
        using IndexMap = std::unordered_map<uint64_t, size_t>;
        
        NANO_SOA_DENSE_TABLE(IndexTable, (store, size_t), (item, size_t))
        NANO_SOA_DENSE_TABLE(GroupTable, (include_mask, uint64_t), (exclude_mask, uint64_t), (members, IndexTable))
        NANO_SOA_SPARSE_TABLE(EntityTable, (unique, bool), (version, size_t), (component_index, size_t), (archetype_index, size_t))
        NANO_SOA_SPARSE_TABLE(ArchetypeTable, (unique, bool), (version, size_t), (end, size_t), (mask, uint64_t), (memberships, IndexTable))

        template <typename... Ts>
        struct Select {};
        template <typename... Ts>
        struct Include {};
        template <typename... Ts>
        struct Exclude {};

        template <typename... Ts>
        using QueryTable = std::tuple<ComponentRow<Ts>&...>;

        template <typename... Ts>
        struct QueryData 
        {
            size_t              group;
            GroupTable&         groups;
            ArchetypeTable&     archetypes;
            QueryTable<Ts...>   components;
        };

        template <typename... Ts>
        class QueryIterator
        {
            size_t              m_current_entity = 0;
            size_t              m_current_archetype = 0;
            QueryData<Ts...>    m_data;
            public:
            QueryIterator(QueryData<Ts...>& data): m_data(data) {}
            auto operator*() -> Item<Ts...>;
            bool operator!=(const QueryIterator<Ts...>& other);
            void operator++();
        };

        template <typename... Ts>
        struct Query;
        template <typename... Ts>
        struct Query<Select<Ts...>> { using Result = Query<Select<Ts...>, Include<>, Exclude<>>; };
        template <typename... Ts, typename... Is>
        struct Query<Select<Ts...>, Include<Is...>> { using Result = Query<Select<Ts...>, Include<Is...>, Exclude<>>; };
        template <typename... Ts, typename... Es>
        struct Query<Select<Ts...>, Exclude<Es...>> { using Result = Query<Select<Ts...>, Include<>, Exclude<Es...>>; };
        template <typename... Ts, typename... Is, typename... Es>
        struct Query<Select<Ts...>, Include<Is...>, Exclude<Es...>> { 
            using Result = Query<Select<Ts...>, Include<Is...>, Exclude<Es...>>; 
            
            Query(QueryData<Ts...>& data): m_data(data) {};
            auto begin() -> QueryIterator<Ts...>;
            auto end() -> QueryIterator<Ts...>;

            private: 
            QueryData<Ts...> m_data;
        };

        struct EntityCreatedEventArgs   { Id entity; };
        struct EntityDestroyedEventArgs { Id entity; };
        using EntityCreatedEvent        = events::Event<EntityCreatedEventArgs>;
        using EntityDestroyedEvent      = events::Event<EntityDestroyedEventArgs>;

        struct ArchetypeCreatedArgs   { Id archetype; };
        struct ArchetypeDestroyedArgs { Id archetype; };
        using ArchetypeCreatedEvent   = events::Event<ArchetypeCreatedArgs>;
        using ArchetypeDestroyedEvent = events::Event<ArchetypeDestroyedArgs>;

        template <typename T>
        struct ComponentAddedEventArgs   { Id entity; };
        template <typename T>
        struct ComponentRemovedEventArgs { Id entity; };
        template <typename T>
        using ComponentAddedEvent        = events::Event<ComponentAddedEventArgs<T>>;
        template <typename T>
        using ComponentRemovedvent       = events::Event<ComponentRemovedEventArgs<T>>;    

        template <typename... Ts>
        class Registry 
        {   
            public:

            using StaticComponents = std::tuple<Id, ChildOfComponent, ParentOfComponent>;
            using CustomComponents = std::tuple<Ts...>;
            using Components = meta::concat_tuples<StaticComponents, CustomComponents>::type;
            using ComponentTable = meta::spread_tuple<ComponentRow, Components>::type;
            
            static inline constexpr size_t STATIC_COMPONENT_COUNT = std::tuple_size_v<StaticComponents>;
            static inline constexpr size_t CUSTOM_COMPONENT_COUNT = std::tuple_size_v<CustomComponents>;
            static inline constexpr size_t TOTAL_COMPONENT_COUNT = CUSTOM_COMPONENT_COUNT + STATIC_COMPONENT_COUNT;
            static inline constexpr size_t MAX_ARCHETYPE_COUNT = 1 << TOTAL_COMPONENT_COUNT;
            static inline constexpr size_t MAX_COMPONENT_COUNT = 64;

            static_assert(
                TOTAL_COMPONENT_COUNT <= MAX_COMPONENT_COUNT, 
                "Component cap exceeded: 64. Entity ids, Children and Parent components cap the amount of dynamic components at 61."
            );

            struct Data 
            {
                TaskPool               tasks;

                GroupTable             groups;
                EntityTable            entities;
                ArchetypeTable         archetypes;
                ComponentTable         components;

                IndexMap               archetype_index;
                IndexMap               group_include_index;
                IndexMap               group_exclude_index;
            };

            TaskPool               tasks;

            GroupTable             groups;
            EntityTable            entities;
            ArchetypeTable         archetypes;
            ComponentTable         components;

            IndexMap               archetype_index;
            IndexMap               group_include_index;
            IndexMap               group_exclude_index;

            bool is_root(Id id);
            bool is_child(Id id);
            bool is_parent(Id id);
            bool is_parent_of(Id id, Id child);

            auto create() -> Id;

            void make_child(Id id, Id parent_id);
            void make_unique(Id id);

            void destroy(Id id); 
            template <typename Q>
            void destroy(Id id);

            template <typename Q>
            auto query() -> Q::Result;

            template <typename C>
            bool has_component(Id id);
            template <typename C>
            void add_component(Id id, const C&& component);
            template <typename C> 
            auto get_component(Id id) -> C&;
            template <typename C>
            auto try_get_component(Id id) -> Item<C>;

            static inline auto ReadData() -> const Data&; 

            static inline bool Match(uint64_t mask, uint64_t include, uint64_t exclude);

            template <typename... Cs>
            static inline auto Bitmask() -> uint64_t;

            static inline bool HasChild(Id parent_id, Id child_id);
            template <typename C>
            static inline bool HasComponent(Id id);
            template <typename... Cs>
            static inline bool HasComponents(Id id);

            static inline bool IsRoot(Id id);
            static inline bool IsParent(Id id);
            static inline bool IsChild(Id id);

            template <typename... Cs>
            static inline auto CreateEntity(const Cs&&... components) -> Id;
            template <typename... Cs>
            static inline void CreateEntities(size_t count, const Cs&&... components);

            static inline void MakeChild(Id parent_id, Id child_id);
            static inline void MakeUnique(Id id);

            template <typename C>
            static inline void AddComponent(const C&& component);
            template <typename... Cs>
            static inline void AddComponents(const Cs&&... components);

            static inline void FreeChild(Id child_id);
            static inline void FreeChildren(Id parent_id);

            static inline void RemoveChild(Id child_id);
            static inline void RemoveChildren(Id parent_id);
            static inline void RemoveEntity(Id id);
            template <typename C>
            static inline void RemoveComponent(Id id);
            template <typename... Cs>
            static inline void RemoveComponents(Id id);

            static inline auto GetRootOf(Id id) -> Id;
            static inline auto GetParentOf(Id id) -> Id;
            template <typename C>
            static inline auto GetComponent(Id id) -> C&;
            template <typename... Cs>
            static inline auto GetComponents(Id id) -> Item<Cs...>;
            template <typename C>
            static inline auto TryGetComponent(Id id) -> Item<C>;
            template <typename... Cs>
            static inline auto TryGetComponents(Id id) -> Option<Cs...>;
            template <typename... Cs>
            static inline auto TryGetAnyComponents(Id id) -> Item<Option<Cs>...>;

            template <typename Q>
            static inline auto Iter();
            
            static inline void Queue(Task&& task);
            static inline void Update();

            static inline void PropagateUp(Id id, Task task);
            static inline void PropagateDown(Id id, Task task);
            static inline void PropagateAcross(Id id, Task task);

            private:
                static inline Data m_data;
        };
    };

    namespace client 
    {
        struct Window;
        struct Viewport;
        struct Renderer;
    };

    namespace schedule {};
};
