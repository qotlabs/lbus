// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

/**
 * @file
 * @brief JSON forward declarations.
 *
 * This header does not depend on Boost.Property Tree. Therefore, if the user
 * does not use JSON methods then Boost is not required to install.
 */

#pragma once

#include <string>

namespace boost::property_tree
{

template<typename Key, typename Data, typename KeyCompare>
class basic_ptree;

} // namespace boost::property_tree

namespace lbus
{

/// Type for storing configuration.
using PropertyTree = boost::property_tree::basic_ptree<std::string, std::string,
													   std::less<std::string>>;

} // namespace lbus
