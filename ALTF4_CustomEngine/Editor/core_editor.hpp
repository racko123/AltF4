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
			void SetScene(std::string scene);
			void SetGameMode(GameMode targetMode);
			int Run();
		
		protected:
			// Defined in a different cpp file
			void DrawGameView();
			void DrawInspector();
			void DrawAssetView();
			void DrawConsole();

			void DrawEditorGUI();

		private:
			std::string currentScene;
			GameMode mode;
			GameState currentGameState;

			GLuint framebuffer;
			GLuint texture;

			std::unique_ptr<Window::ImGuiHelper> imguiHelper;
			std::unique_ptr<Engine::GameEngine> gameEngine;

			EditorHelper editorHelper;
	};
}