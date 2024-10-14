#pragma once

#include "behaviour.hpp"

namespace Engine
{
	class LuaBehaviour : public Behaviour
	{
		public:
			void Start(size_t identifier) override
			{
				if (startFunction_) startFunction_(identifier);
			}

			void Update(size_t identifier) override
			{
				if (updateFunction_) updateFunction_(identifier);
			}

			void Exit(size_t identifier) override
			{
				if (exitFunction_) exitFunction_(identifier);
			}

			void SetBehaviour(std::function<void(size_t)> const& startFunction,
							  std::function<void(size_t)> const& updateFunction,
							  std::function<void(size_t)> const& exitFunction)
			{ 
				startFunction_ = startFunction;
				updateFunction_ = updateFunction;
				exitFunction_ = exitFunction;
			}

		private:
			std::function<void(size_t)> startFunction_;
			std::function<void(size_t)> updateFunction_;
			std::function<void(size_t)> exitFunction_;
	};
}