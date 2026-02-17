#pragma once
#include "Definitions.h"
#include "StringHash.h"
#include "VariadicMacroHelper.h"

#include <type_traits>

using EventID = uint32;

namespace th
{
	struct Event
	{
		virtual ~Event() = default;
		virtual const char* ToChar() const = 0;
		virtual Event* Clone() = 0;
		virtual EventID GetID() const = 0;
		// NOTE: DERIVED CLASSES MUST IMPLEMENT the following method.
		// static EventID GetEventID();
		template<typename T>
		T* GetAs()
		{
			static_assert(std::is_base_of<Event, T>::value);
			return reinterpret_cast<T*>(this);
		}
	};
}

#define _EVENT_ARG(v) v;

#define EVENT_TYPE(event_name, ...)	\
	struct event_name final : public th::Event	\
	{	\
	public:	\
		event_name() = default;	\
		event_name(const event_name&) = default;	\
		~event_name() = default;	\
		const char* ToChar() const final override { return #event_name; }	\
		EventID GetID() const final override { return CHASH(#event_name); }	\
		th::Event* Clone() final override	\
		{	\
			event_name* e = new event_name(*this);	\
			return e;	\
		}	\
		static EventID GetEventID() { return CHASH(#event_name); }	\
		APPLY_ON_EACH(_EVENT_ARG, __VA_ARGS__)	\
	}