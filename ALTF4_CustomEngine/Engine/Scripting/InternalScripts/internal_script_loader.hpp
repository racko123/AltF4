#pragma once

namespace Engine
{
	class ScriptingManager;

	struct InternalScriptLoader
	{
		static void LoadNativeScripts(ScriptingManager& manager);
	};
}