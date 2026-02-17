#pragma once

#include <string>

namespace tg
{
	using TLevelID = std::string;

	class Level
	{
	public:
		
		Level(const TLevelID& name)
			: m_ID(name)
		{}

		virtual ~Level() = default;

		const TLevelID& GetNext() const { return m_Next; }
		void SetNext(const TLevelID& next) { m_Next = next; }

		void TransitionState()
		{
			m_Transition = true;
		}
		bool IsTransitioning() const { return m_Transition; }

		virtual void InitArchetypes() = 0;
		virtual void Create() = 0;
		virtual void Update(float dt) = 0;
		virtual void LateUpdate() {}
		virtual void Exit() {}
		virtual const std::string GetWaveDataPath() const = 0;

		void Init()
		{
			InitArchetypes();
			Create();
		}

	private:
		TLevelID m_ID;
		TLevelID m_Next;

		bool m_Transition = false;
	};
}