// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include "main.h"
#include <type_traits>
#include <string>
#include <sstream>

namespace check
{

struct No {};

using Stream = std::stringstream;

template<typename T>
No operator<<(const Stream &, const T &);

// Checks whether operator<< is defined for class T
template<typename T>
struct PrintExists
{
	static constexpr bool value = !std::is_same<
		decltype(std::declval<Stream>() << std::declval<T>()), No>::value;
};

} // Namespace check

template<typename T>
class ArrayView
{
public:
	using Value = T;
	using Index = ptrdiff_t;
	using Size = size_t;

	ArrayView(): ptr(nullptr), size(0) {}
	ArrayView(Value *ptr, Size size): ptr(ptr), size(size) {}
	Size len() const { return size; }
	py::iterator iter() { return py::make_iterator(ptr, ptr + size); }
	void setItem(Index i, const Value &val) { operator[](i) = val; }
	Value& operator[](Index i)
	{
		if(i < 0)
			i += size;
		if(!(0 <= i && static_cast<Size>(i) < size))
			throw py::index_error("array index = " + std::to_string(i) +
								  " out of range");
		return ptr[i];
	}

	template<typename U = Value>
	typename std::enable_if_t<check::PrintExists<U>::value,
	std::string> repr() const
	{
		std::stringstream s;
		s << "[";
		for(Index i = 0; i < static_cast<Index>(size) - 1; i++)
			s << ptr[i] << ", ";
		if(size > 0)
			s << ptr[size - 1];
		s << "]";
		return s.str();
	}

	template<typename U = Value>
	typename std::enable_if_t<!check::PrintExists<U>::value,
	std::string> repr() const
	{
		std::stringstream s;
		s << "<ArrayView[" << size << "] at " << std::hex << ptr << ">";
		return s.str();
	}

private:
	Value *ptr;
	Size size;
};

template<typename T, typename... Args>
void bindArray(py::handle scope, const char *name, Args&&... args)
{
	using View = ArrayView<T>;
	py::class_<View>(scope, name, py::module_local(), std::forward(args)...)
		.def("__len__", &View::len)
		.def("__getitem__", &View::operator[], py::return_value_policy::reference_internal)
		.def("__setitem__", &View::setItem)
		.def("__iter__", &View::iter, py::keep_alive<0, 1>())
		.def("__repr__", [](const View &v) { return v.repr(); })
		;
}

template <typename type, typename... options>
class class_: public py::class_<type, options...>
{
private:
	using Base = py::class_<type, options...>;

public:
	// Inherit constructor
	using Base::class_;

	// Redefine def-like methods to return this class reference
	template <typename... Args> class_ &def(Args... args) {
		Base::def(args...); return *this; }
	template <typename... Args> class_ &def_buffer(Args... args) {
		Base::def_buffer(args...); return *this; }
	template <typename... Args> class_ &def_cast(Args... args) {
		Base::def_cast(args...); return *this; }
	template <typename... Args> class_ &def_property(Args... args) {
		Base::def_property(args...); return *this; }
	template <typename... Args> class_ &def_property_readonly(Args... args) {
		Base::def_property_readonly(args...); return *this; }
	template <typename... Args> class_ &def_property_readonly_static(Args... args) {
		Base::def_property_readonly_static(args...); return *this; }
	template <typename... Args> class_ &def_property_static(Args... args) {
		Base::def_property_static(args...); return *this; }
	template <typename... Args> class_ &def_readonly(Args... args) {
		Base::def_readonly(args...); return *this; }
	template <typename... Args> class_ &def_readonly_static(Args... args) {
		Base::def_readonly_static(args...); return *this; }
	template <typename... Args> class_ &def_readwrite(Args... args) {
		Base::def_readwrite(args...); return *this; }
	template <typename... Args> class_ &def_readwrite_static(Args... args) {
		Base::def_readwrite_static(args...); return *this; }
	template <typename... Args> class_ &def_static(Args... args) {
		Base::def_static(args...); return *this; }

	template<typename C, typename Value, size_t size, typename... Extra>
	class_ &def_array(const char *name, Value (C::*array)[size],
					  const Extra&... extra)
	{
		static_assert(std::is_same<C, type>::value || std::is_base_of<C, type>::value,
					  "def_array() requires a class member (or base class member)");
		try
		{
			bindArray<Value>(py::handle(), "ArrayView");
		}
		catch(std::runtime_error &)
		{
			// Ignore if already binded
		}
		Base::def_property(
			name,
			[array](C &c) // Getter
			{
				return ArrayView<Value>(c.*array, size);
			},
			[array](C &c, const py::list &l) // Setter
			{
				if(size != l.size())
					throw py::value_error("Length of the list must be equal to " +
										  std::to_string(size) + ".");
				for(size_t i = 0; i < size; i++)
					(c.*array)[i] = l[i].cast<Value>();
			},
			py::keep_alive<0, 1>(),
			extra...);
		return *this;
	}
};
