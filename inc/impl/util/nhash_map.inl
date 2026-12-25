//  MIT License
//
//  Copyright (c) 2025-2026 有个小小杜
//
//  Created by 有个小小杜
//

#pragma once

#include "../../util/nhash_map.hpp"

namespace ntr
{

template <class Key, class Value>
const typename nhash_map_table_traits<Key, Value>::key_type&
nhash_map_table_traits<Key, Value>::get_key(const value_type& value)
{
    return value.first;
}

template <class Key, class Value, class Hash, class Allocator>
NTR_INLINE void
nhash_map<Key, Value, Hash, Allocator>::insert_or_assign(const key_type& key,
                                                         const mapped_type& value)
{
    forward_insert_or_assign(key, value);
}

template <class Key, class Value, class Hash, class Allocator>
NTR_INLINE void
nhash_map<Key, Value, Hash, Allocator>::insert_or_assign(const key_type& key,
                                                         mapped_type&& value)
{
    forward_insert_or_assign(key, std::move(value));
}

template <class Key, class Value, class Hash, class Allocator>
NTR_INLINE typename nhash_map<Key, Value, Hash, Allocator>::mapped_type&
nhash_map<Key, Value, Hash, Allocator>::at(const key_type& key)
{
    iterator it = hash_table_type::find(key);
    NTR_DASSERT(it != hash_table_type::end(),
                "nhash_map<Key, Value, Hash, Allocator>::at : invalid key");
    return it->second;
}

template <class Key, class Value, class Hash, class Allocator>
NTR_INLINE const typename nhash_map<Key, Value, Hash, Allocator>::mapped_type&
nhash_map<Key, Value, Hash, Allocator>::at(const key_type& key) const
{
    iterator it = hash_table_type::find(key);
    NTR_DASSERT(it != hash_table_type::end(),
                "nhash_map<Key, Value, Hash, Allocator>::at : invalid key");
    return it->second;
}

template <class Key, class Value, class Hash, class Allocator>
NTR_INLINE typename nhash_map<Key, Value, Hash, Allocator>::mapped_type&
nhash_map<Key, Value, Hash, Allocator>::operator[](const key_type& key)
{
    iterator it = hash_table_type::insert(value_type(key, mapped_type()));
    return it->second;
}

template <class Key, class Value, class Hash, class Allocator>
NTR_INLINE const typename nhash_map<Key, Value, Hash, Allocator>::mapped_type&
nhash_map<Key, Value, Hash, Allocator>::operator[](const key_type& key) const
{
    iterator it = hash_table_type::insert(value_type(key, mapped_type()));
    return it->second;
}

template <class Key, class Value, class Hash, class Allocator>
template <class ValueType>
NTR_INLINE void
nhash_map<Key, Value, Hash, Allocator>::forward_insert_or_assign(const key_type& key,
                                                                 ValueType&& value)
{
    iterator it = hash_table_type::insert(value_type(key, mapped_type()));
    it->second = std::forward<ValueType>(value);
}

} // namespace ntr