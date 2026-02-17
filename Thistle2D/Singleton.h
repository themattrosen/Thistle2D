#pragma once

namespace th
{
	template<typename T>
	class Singleton
	{
	public:
		static constexpr inline T& Instance()
		{
			static T s_instance;
			return s_instance;
		}
	};
}