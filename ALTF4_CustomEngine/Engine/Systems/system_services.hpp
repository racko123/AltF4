/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       system_services.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains the declaration for the System Service class that stores
            the references of services such as component creation, object creation and
            events.
\log        24/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __SYSTEM_SERVICES__
#define __SYSTEM_SERVICES__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Reference application data
#include "../../Window/Application/glfw_application.hpp"

// Reference console
#include "../../Window/Console/console.hpp"

// Includes for service managers
#include "../Components/component_manager.hpp"
#include "../Objects/game_object_manager.hpp"
#include "../Events/event_manager.hpp"
#include "../Inputs/input_manager.hpp"
#include "../Scenes/scene_manager.hpp"
#include "../Scripting/scripting_manager.hpp"
#include "../Performance/performance_viewer_manager.hpp"
#include "../Assets/asset_manager.hpp"
#include "../Graphics/graphics_manager.hpp"
#include "../Audio/audio_manager.hpp"
#include "../Camera/camera_manager.hpp"
#include "../Animation/animation_manager.hpp"
#include "../Font/font_manager.hpp"
#include "../AI/ai_manager.hpp"

// Includes for component referencing
#include "Physics/physics_component.hpp"
#include "Transform/transform_component.hpp"
#include "Graphics/texture_component.hpp"
#include "Graphics/color_component.hpp"
#include "Collision/collision_component.hpp"
#include "Logic/logic_component.hpp"
#include "Timer/timer_component.hpp"
#include "Animation/animation_component.hpp"
#include "Camera/camera_component.hpp"
#include "Audio/audio_component.hpp"
#include "Physics/forces_component.hpp"
#include "Graphics/text_component.hpp"
#include "AI/ai_component.hpp"

//===================//
//  DEFINES
//===================//

// Preprocessor for easier accessing
#define GAME_OBJECT_MANAGER         services_.GetGameObjectManager()
#define EVENT_MANAGER               services_.GetEventManager()
#define COMPONENT_MANAGER           services_.GetComponentManager()
#define INPUT_MANAGER               services_.GetInputManager()
#define SCENE_MANAGER               services_.GetSceneManager()
#define SCRIPT_MANAGER              services_.GetScriptingManager()
#define PERFORMANCE_VIEWER_MANAGER  services_.GetPerformanceManager()
#define ASSET_MANAGER               services_.GetAssetManager()
#define GRAPHICS_MANAGER            services_.GetGraphicsManager()
#define AUDIO_MANAGER               services_.GetAudioManager()
#define CAMERA_MANAGER              services_.GetCameraManager()
#define ANIMATION_MANAGER           services_.GetAnimationManager()
#define FONT_MANAGER                services_.GetFontManager()
#define AI_MANAGER                  services_.GetAIManager()

#define DELTA_TIME                  services_.GetDeltaTime()
#define DELTA_TIME_EXPLICIT         static_cast<float>(Window::GLFWApplication::deltaTime)
#define FIXED_DELTA_TIME            static_cast<float>(Window::GLFWApplication::fixedDeltaTime)

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
    // A wrapper class to manage game systems and their dependencies
    class SystemServices
    {
        public:
            // Constructor to setup the references to each managers
            SystemServices(GameObjectManager& gameObjectManager,
                ComponentManager& componentManager,
                EventManager& eventManager,
                InputManager& inputManager,
                SceneManager& sceneManager,
                ScriptingManager& scriptingManager,
                PerformanceViewer& performanceManager,
                AssetManager& assetManager,
                GraphicsManager& graphicsManager,
                AudioManager& audioManager,
                CameraManager& cameraManager,
                AnimationManager& animationManager,
                FontManager& fontManager,
                AIManager& aiManager)

                : gameObjectManager_(gameObjectManager),
                componentManager_(componentManager),
                eventManager_(eventManager),
                inputManager_(inputManager),
                sceneManager_(sceneManager),
                scriptingManager_(scriptingManager),
                performanceManager_(performanceManager),
                assetManager_(assetManager),
                graphicsManager_(graphicsManager),
                audioManager_(audioManager),
                cameraManager_(cameraManager),
                animationManager_(animationManager),
                fontManager_(fontManager),
                aiManager_(aiManager)
            {
            
            }

            // Getter for GameObjectManager
            GameObjectManager& GetGameObjectManager() { return gameObjectManager_; }

            // Getter for ComponentManager
            ComponentManager& GetComponentManager() { return componentManager_; }

            // Getter for EventManager
            EventManager& GetEventManager() { return eventManager_; }

            // Getter for InputManager
            InputManager& GetInputManager() { return inputManager_; }

            // Getter for SceneManager
            SceneManager& GetSceneManager() { return sceneManager_; }

            // Getter for ScriptingManager
            ScriptingManager& GetScriptingManager() { return scriptingManager_; }

            // Getter for PerformanceManager
            PerformanceViewer& GetPerformanceViewer() { return performanceManager_; }

            // Getter for AssetManager
            AssetManager& GetAssetManager() { return assetManager_; }

            // Getter for GraphicsManager
            GraphicsManager& GetGraphicsManager() { return graphicsManager_; }

            // Getter for AudioManager
            AudioManager& GetAudioManager() { return audioManager_; }

            // Getter for CameraManager
            CameraManager& GetCameraManager() { return cameraManager_; }

            // Getter for AnimationManager
            AnimationManager& GetAnimationManager() { return animationManager_; }

            // Getter for FontManager
            FontManager& GetFontManager() { return fontManager_; }

            // Getter for AIManager
            AIManager& GetAIManager() { return aiManager_; }
            
            // Get Delta Time
            float GetDeltaTime() { return static_cast<float>(Window::GLFWApplication::deltaTime); }

        private:
            // References to each managers
            GameObjectManager& gameObjectManager_;
            ComponentManager& componentManager_;
            EventManager& eventManager_;
            InputManager& inputManager_;
            SceneManager& sceneManager_;
            ScriptingManager& scriptingManager_;
            PerformanceViewer& performanceManager_;
            AssetManager& assetManager_;
            GraphicsManager& graphicsManager_;
            AudioManager& audioManager_;
            CameraManager& cameraManager_;
            AnimationManager& animationManager_;
            FontManager& fontManager_;
            AIManager& aiManager_;
    };
}
#endif// __SYSTEM_SERVICES__