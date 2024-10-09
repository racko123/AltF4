#pragma once

#include "../Engine/core_engine.hpp"
#include "editor_helper.hpp"

namespace Editor
{
	enum class GameMode : char
	{
		Editor,
		Standalone
	};

	enum class GameState : char
	{
		Playing,
		Paused,
		Stopped
	};

	class GameEditor
	{
		public:
			std::string currentScene;
			GameMode mode;
			GameState currentGameState;

			void SetScene(std::string scene);
			void SetGameMode(GameMode targetMode);
			void EditorGUI();
			int Run();
		
		private:		
			GLuint framebuffer;
			GLuint texture;
			std::unique_ptr<Window::Console> console;
			std::unique_ptr<Window::ImGuiHelper> imguiHelper;
			std::unique_ptr<Engine::GameEngine> gameEngine;
			EditorHelper editorHelper;
	};
}