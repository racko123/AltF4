#pragma once

#include "behaviour.hpp"

namespace Engine
{
	class LuaBehaviour : public Behaviour
	{
		public:
			friend class LogicSystem;

			LuaBehaviour(sol::state& luaInterpretor, sol::table luaObject, Engine::SystemServices& services)
				: Behaviour(services), luaInterpretor_(luaInterpretor), luaObject_(luaObject) {}

			void Start(size_t identifier) override
			{
				if (luaObject_.valid() == false || 
					luaObject_["Start"].valid() == false) return;

				luaObject_["Start"](luaInterpretor_, identifier);
			}

			void Update(GameObject identifier) override
			{
				if (luaObject_.valid() == false || 
					luaObject_["Update"].valid() == false) return;

				luaObject_["Update"](luaInterpretor_, identifier);
			}

			void Exit(GameObject identifier) override
			{
				if (luaObject_.valid() == false || 
					luaObject_["Exit"].valid() == false) return;

				luaObject_["Exit"](luaInterpretor_, identifier);
			}

		private:
			sol::state& luaInterpretor_;
			sol::table luaObject_;
	};
}