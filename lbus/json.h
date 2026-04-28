// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

/**
 * @file
 * @brief JSON types and helper functions.
 *
 * This header includes Boost.Property Tree.
 */

#pragma once

#include <lbus/lbus.h>
#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/json_parser.hpp>

namespace lbus
{

namespace detail
{

template<typename T>
struct IsStaticArray: std::false_type {};

template<typename T, size_t N>
struct IsStaticArray<std::array<T, N>>: std::true_type {};

template<typename T, size_t N>
struct IsStaticArray<T[N]>: std::true_type {};

template<typename T>
using ElementType = std::decay_t<decltype(*std::begin(std::declval<T&>()))>;

} // namespace detail

/// Type for storing configuration.
using PropertyTree = boost::property_tree::ptree;

/// Read JSON file to the property tree.
using boost::property_tree::read_json;

/// Write JSON file from the property tree.
using boost::property_tree::write_json;

/**
 * @brief Put array into the property tree.
 * @tparam T - type of elements in the tree.
 * @tparam Container - type of contaier.
 * @param tree - parent property tree.
 * @param path - path of the array in the parent tree.
 * @param array - container with values.
 * @return Reference to the array in the tree.
 */
template<typename T, typename Container>
PropertyTree& putArray(PropertyTree &tree,
                       const PropertyTree::path_type &path,
                       const Container &array)
{
    PropertyTree &child = tree.put_child(path, {});
    for(auto &a: array)
    {
        PropertyTree elem;
        elem.put_value<T>(a);
        child.push_back({"", std::move(elem)});
    }
    return child;
}

/**
 * @brief Put array into the property tree.
 *
 * This is a helper template that deduces type of elements in the property tree
 * from the container elements.
 */
template<typename Container>
PropertyTree& putArray(PropertyTree &tree,
                       const PropertyTree::path_type &path,
                       const Container &array)
{
	return putArray<detail::ElementType<Container>, Container>(tree, path, array);
}

/**
 * @brief Get array from the property tree.
 * @tparam T - type of elements in the tree.
 * @tparam Container - type of contaier. It may be dynamic or static-sized one.
 * Dynamic-sized containers must support methods `clear()` and `insert()`, as
 * for example `std::vector` or `std::list`. Static containers are by definition
 * `std::array` or plain C-array.
 * @param tree - parent property tree.
 * @param path - path of the array in the parent tree.
 * @param array - container for storing values.
 * @param value - default value to insert. This is only useful for static-sized
 * container.
 * @throw Exception if the number of elements in the node with path `path`
 * is greater than the static array size.
 *
 * If there is no node with path `path` in the `tree` then `array` is cleared
 * (for dynamic size) or filled with the default value (for static size).
 */
template<typename T, typename Container>
void getArray(const PropertyTree &tree,
			  const PropertyTree::path_type &path,
			  Container &array, T value = {})
{
    auto child = tree.get_child_optional(path);
    if constexpr (detail::IsStaticArray<Container>::value)
    {
        auto begin = std::begin(array);
        auto end = std::end(array);
        const size_t size = std::distance(begin, end);
        if(child)
        {
            if(child->size() > size)
                throw Exception("getArray: number of elements in the tree = " +
                    std::to_string(child->size()) + " must be <= array size = " +
                    std::to_string(size));
            for(const auto &elem: *child)
                *begin++ = elem.second.get_value<T>();
        }
        for(; begin != end; begin++)
            *begin = value;
    }
    else
    {
        array.clear();
        if(child)
            for(const auto &elem: *child)
				array.insert(array.end(), elem.second.get_value<T>());
    }
}

/**
 * @brief Get array from the property tree.
 *
 * This is a helper template that deduces type of elements in the property tree
 * from the container elements.
 */
template<typename Container>
void getArray(const PropertyTree &tree,
			  const PropertyTree::path_type &path,
			  Container &array,
			  detail::ElementType<Container> value = {})
{
	return getArray<detail::ElementType<Container>, Container>(tree, path, array, value);
}

} // namespace lbus
