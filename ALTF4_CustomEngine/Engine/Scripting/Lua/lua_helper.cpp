/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		lua_helper.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the definitions for loading Lua scripts and
			registering them with the scripting manager. This file also handle bindings to
			allow Lua to interface with C++ functions namely SystemServices.
\log		14/09/24 - Created file
			21/11/24 - Added new functions to lua to interface with C++ functions
			17/01/25 - Added support for array data
			30/01/25 - Added new functions to lua to interface with C++ functions
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "lua_helper.hpp"

//===================//
//  DEFINTIIONS
//===================//

bool Engine::LuaScriptLoader::Load(ScriptingManager& manager)
{
	try
	{
		for (auto& entry : std::filesystem::recursive_directory_iterator(scriptFilePath))
		{
			if (entry.path().extension() == ".lua")
			{
				std::string fileName = entry.path().filename().string();
				std::string behaviourName = fileName.substr(0, fileName.find_last_of('.'));
				manager.RegisterLuaBehaviour(behaviourName, entry.path().string());
			}
		}

		return true;
	}
	catch (std::exception const& exception)
	{
		Window::Console::Log(exception.what());
		return false;
	}
}

void Engine::LuaScriptBinder::Setup(sol::state& luaInterpretor, SystemServices& services)
{
	// Initialise Lua
	luaInterpretor.open_libraries(sol::lib::base, sol::lib::math);
	luaInterpretor.open_libraries(sol::lib::base, sol::lib::table);
	luaInterpretor.open_libraries(sol::lib::base, sol::lib::string);

	luaInterpretor.set_function("Log", &Window::Console::Log);

	//===================//
	//  VECTOR 2D
	//===================//

	luaInterpretor.new_usertype<Vector2D>(
		// Vector2D has a default constructor and a parameterised contructor
		"Vector2D", sol::no_constructor, //sol::constructors<Vector2D(), Vector2D(float, float)>(),
		// Variables for Vector2D
		"x", &Vector2D::x,
		"y", &Vector2D::y,
		// Operator overloads for Vector2D
		sol::meta_function::addition, static_cast<Vector2D(*)(Vector2D const&, Vector2D const&)>(operator+),
		sol::meta_function::subtraction, static_cast<Vector2D(*)(Vector2D const&, Vector2D const&)>(operator-),
		sol::meta_function::multiplication, static_cast<Vector2D(*)(Vector2D const&, float)>(operator*),
		sol::meta_function::division, static_cast<Vector2D(*)(Vector2D const&, float)>(operator/)
	);

	luaInterpretor.set_function("DotVector", &ComputeDotProduct);
	luaInterpretor.set_function("DistanceVector", &ComputeDistance);
	luaInterpretor.set_function("LengthVector", &ComputeLength);

	luaInterpretor.set_function("RotateVector", [](Vector2D const& v, float angle)
		{
			Vector2D nv;
			float cosA = cosf(angle);
			float sinA = sinf(angle);

			nv.x = cosA * v.x - sinA * v.y;
			nv.y = sinA * v.x + cosA * v.y;
			return nv;
		});

	luaInterpretor.set_function("NormaliseVector", [](Vector2D const& v) 
		{ 
			Vector2D nv;
			NormalizeVector(v, nv);
			return nv;
		});

	luaInterpretor.set_function("Vector2D", [](){ return Vector2D(); });
	luaInterpretor.set_function("Vector2D", [](float x, float y) { return Vector2D(x, y); });

	//===================//
	//  COLOR 4D
	//===================//

	luaInterpretor.new_usertype<Color4D>(
		// Color4D has a default constructor and a parameterised contructor
		"Color4D", sol::no_constructor,
		// Variables for Color4D
		"red", &Color4D::red,
		"green", &Color4D::green,
		"blue", &Color4D::blue,
		"alpha", &Color4D::alpha
	);
	luaInterpretor.set_function("Color4D", []() { return Color4D(PresetColor::COLOR_WHITE); });
	luaInterpretor.set_function("Color4D", [](float r, float g, float b, float a) { return Color4D(r, g, b, a); });

	//===================//
	//  TRANSFORM CMP
	//===================//

	luaInterpretor.new_usertype<TransformComponent>(
		// TransformComponent is not allowed to be constructed
		"TransformComponent", sol::no_constructor,
		// Variables for TransformComponent
		"position", &TransformComponent::position,
		"rotation", &TransformComponent::rotation,
		"scale", &TransformComponent::scale,
		"tag", &TransformComponent::tag
	);

	// Get Transform function
	luaInterpretor.set_function("GetTransform", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<TransformComponent>(identifier);
		});

	//===================//
	//  FORCES CMP
	//===================//

	luaInterpretor.new_usertype<ForcesComponent>(
		// ForcesComponent is not allowed to be constructed
		"ForcesComponent", sol::no_constructor,
		// Functions for ForcesComponent
		"AddForce", &ForcesComponent::AddForce,
		"SetForce", &ForcesComponent::SetForce,
		"SetAllForces", &ForcesComponent::SetAllForces
	);

	// Get Forces function
	luaInterpretor.set_function("GetForces", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<ForcesComponent>(identifier);
		});

	// Forces functions
	//luaInterpretor.set_function("ActivateForces", &ActivateForces);	//activate ALL forces
	//luaInterpretor.set_function("ClearForces", &ClearForces);		//clears ALL forces
	//
	//luaInterpretor.set_function("AddForce", []						//adds a force
	//(ForcesComponent& forcesComponent, Vector2D& direction, float magnitude, float lifetime)
	//{ forcesComponent.AddForce(direction, magnitude, lifetime); });

	//===================//
	//  TIMER CMP
	//===================//
	
	luaInterpretor.new_usertype<TimerComponent>(
		"TimerComponent", sol::no_constructor,
		"duration", &TimerComponent::duration,
		"IsActive", &TimerComponent::IsActive,
		"Start", &TimerComponent::Start,
		"Pause", &TimerComponent::Pause,
		"Resume", &TimerComponent::Resume,
		"Reset", &TimerComponent::Reset,
		"GetElapsedTime", &TimerComponent::GetElapsedTime
	);

	// Get Timer function
	luaInterpretor.set_function("GetTimer", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<TimerComponent>(identifier);
		});

	//===================//
	//  PHYSICS CMP
	//===================//

	luaInterpretor.new_usertype<PhysicsComponent>(
		// PhysicsComponent is not allowed to be constructed
		"PhysicsComponent", sol::no_constructor,
		// Variables for PhysicsComponent
		//"frictionFactor", &PhysicsComponent::frictionFactor,
		"isUsingExternalForces", &PhysicsComponent::isUsingExternalForces,
		"mass", &PhysicsComponent::mass,
		"velocity", &PhysicsComponent::velocity
	);

	// Apply force function
	//luaInterpretor.set_function("AddForce", &ApplyForces);

	// Get Physics function
	luaInterpretor.set_function("GetPhysics", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<PhysicsComponent>(identifier);
		});

	// Remove Physics function
	luaInterpretor.set_function("RemovePhysics", [&services](size_t identifier)
		{
			services.GetGameObjectManager().RemoveComponent<PhysicsComponent>(identifier);
		});

	//===================//
	//  COLLISION CMP
	//===================//

	luaInterpretor.new_usertype<CollisionComponent>(
		// CollisionComponent is not allowed to be constructed
		"CollisionComponent", sol::no_constructor,
		// Functions for CollisionComponent
		"IsColliding", &CollisionComponent::IsColliding,
		"GetTargets", &CollisionComponent::GetTargets,
		"GetActiveTargets", [&services](CollisionComponent& self)
		{
			std::vector<size_t> targets;
			std::copy_if(
				self.collisionTargets.begin(), self.collisionTargets.end(),
				std::back_inserter(targets),
				[&services](size_t const& val)
				{
					return services.GetGameObjectManager().IsGameObjectActive(val);
				}
			);
			return targets;
		},
		"scale", &CollisionComponent::scale
	);

	// Get Collision function
	luaInterpretor.set_function("GetCollision", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<CollisionComponent>(identifier);
		});

	//===================//
	//  COLOR CMP
	//===================//

	luaInterpretor.new_usertype<ColorComponent>(
		// ColorComponent is not allowed to be constructed
		"ColorComponent", sol::no_constructor,
		// Variables for ColorComponent
		"color", &ColorComponent::color_
	);

	// Get Color function
	luaInterpretor.set_function("GetColor", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<ColorComponent>(identifier);
		});

	//===================//
	//  ANIMATION CMP
	//===================//

	luaInterpretor.new_usertype<AnimationComponent>(
		// AnimationComponent is not allowed to be constructed
		"AnimationComponent", sol::no_constructor,
		// Variables for AnimationComponent
		"current", &AnimationComponent::currentAnimation,
		"isActive", &AnimationComponent::isActive,
		"setToStop", &AnimationComponent::setNextAnimationToStop,
		// Functions for AnimationComponent
		"Play", &AnimationComponent::Play,
		"Pause", &AnimationComponent::Pause,
		"Reset", &AnimationComponent::Reset
	);

	// Pause specific systems
	luaInterpretor.set_function("ProxyPause", [&services]()
		{
			services.GetScriptingManager().isInGameStatePaused = true;
		});

	// Resume specific systems
	luaInterpretor.set_function("ProxyResume", [&services]()
		{
			services.GetScriptingManager().isInGameStatePaused = false;
		});

	// Get Animation function
	luaInterpretor.set_function("GetAnimation", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<AnimationComponent>(identifier);
		});

	//===================//
	//  TEXTURE CMP
	//===================//

	luaInterpretor.new_usertype<TextureComponent>(
		// TextureComponent is not allowed to be constructed
		"TextureComponent", sol::no_constructor,
		// Variables for TextureComponent
		"texture", &TextureComponent::modelRef_
	);

	// Get Texture Component function
	luaInterpretor.set_function("GetTexture", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<TextureComponent>(identifier);
		});

	// Set Texture function
	luaInterpretor.set_function("SetTexture", [&services](size_t identifier, std::string model)
		{
			auto& texture = services.GetGameObjectManager().GetComponent<TextureComponent>(identifier);
			texture.SetModel(model);
		});

	// Get Texture Name function
	luaInterpretor.set_function("GetTextureName", [&services](size_t identifier)
		{
			auto& texture = services.GetGameObjectManager().GetComponent<TextureComponent>(identifier);
			return texture.GetModelRef();
		});


	//===================//
	//  TEXT CMP
	//===================//

	luaInterpretor.new_usertype<TextComponent>(
		// TextComponent is not allowed to be constructed
		"TextComponent", sol::no_constructor,
		// Variables for TextureComponent
		"content", &TextComponent::textContent,
		"color", &TextComponent::textColor
	);

	// Get Text Component function
	luaInterpretor.set_function("GetText", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<TextComponent>(identifier);
		});


	//===================//
	//  INPUTS
	//===================//
	
	luaInterpretor["Input"] = &services.GetInputManager();
	luaInterpretor.new_usertype<InputManager>("InputManager",
		"CheckKeyTriggered", &InputManager::CheckKeyTriggered,
		"CheckKeyReleased", &InputManager::CheckKeyReleased,
		"CheckKeyHeld", &InputManager::CheckKeyHeld,
		"CheckMouseButtonTriggered", &InputManager::CheckMouseButtonTriggered,
		"CheckMouseButtonReleased", &InputManager::CheckMouseButtonReleased,
		"CheckMouseButtonHeld", &InputManager::CheckMouseButtonHeld,
		"CheckMouseScreenPosition", &InputManager::CheckMousePos,
		"CheckMouseWorldPosition", [&services]() {
			size_t id = services.GetCameraManager().GetActiveCamera();
			if (services.GetGameObjectManager().IsGameObjectActive(id) &&
				services.GetGameObjectManager().IsComponentActive<TransformComponent>(id))
			{
				return services.GetGameObjectManager().GetComponent<TransformComponent>(id).position + 
					services.GetInputManager().CheckMousePos() - Vector2D(Window::GLFWApplication::windowDefaultWidth / 2.0f,
						Window::GLFWApplication::windowDefaultHeight / 2.0f);
			}

			return services.GetInputManager().CheckMousePos();
		}
	);

	// mouse
	luaInterpretor["LEFT_MOUSE"] = GLFW_MOUSE_BUTTON_1; // can use 0 too
	luaInterpretor["RIGHT_MOUSE"] = GLFW_MOUSE_BUTTON_2; // can use 1 too
	luaInterpretor["MIDDLE_MOUSE"] = GLFW_MOUSE_BUTTON_3; // can use 2 too

	// numeric
	luaInterpretor["KEY_0"] = GLFW_KEY_0;
	luaInterpretor["KEY_1"] = GLFW_KEY_1;
	luaInterpretor["KEY_2"] = GLFW_KEY_2;
	luaInterpretor["KEY_3"] = GLFW_KEY_3;
	luaInterpretor["KEY_4"] = GLFW_KEY_4;
	luaInterpretor["KEY_5"] = GLFW_KEY_5;
	luaInterpretor["KEY_6"] = GLFW_KEY_6;
	luaInterpretor["KEY_7"] = GLFW_KEY_7;
	luaInterpretor["KEY_8"] = GLFW_KEY_8;
	luaInterpretor["KEY_9"] = GLFW_KEY_9;
	// alpha
	luaInterpretor["KEY_A"] = GLFW_KEY_A;
	luaInterpretor["KEY_B"] = GLFW_KEY_B;
	luaInterpretor["KEY_C"] = GLFW_KEY_C;
	luaInterpretor["KEY_D"] = GLFW_KEY_D;
	luaInterpretor["KEY_E"] = GLFW_KEY_E;
	luaInterpretor["KEY_F"] = GLFW_KEY_F;
	luaInterpretor["KEY_G"] = GLFW_KEY_G;
	luaInterpretor["KEY_H"] = GLFW_KEY_H;
	luaInterpretor["KEY_I"] = GLFW_KEY_I;
	luaInterpretor["KEY_J"] = GLFW_KEY_J;
	luaInterpretor["KEY_K"] = GLFW_KEY_K;
	luaInterpretor["KEY_L"] = GLFW_KEY_L;
	luaInterpretor["KEY_M"] = GLFW_KEY_M;
	luaInterpretor["KEY_N"] = GLFW_KEY_N;
	luaInterpretor["KEY_O"] = GLFW_KEY_O;
	luaInterpretor["KEY_P"] = GLFW_KEY_P;
	luaInterpretor["KEY_Q"] = GLFW_KEY_Q;
	luaInterpretor["KEY_R"] = GLFW_KEY_R;
	luaInterpretor["KEY_S"] = GLFW_KEY_S;
	luaInterpretor["KEY_T"] = GLFW_KEY_T;
	luaInterpretor["KEY_U"] = GLFW_KEY_U;
	luaInterpretor["KEY_V"] = GLFW_KEY_V;
	luaInterpretor["KEY_W"] = GLFW_KEY_W;
	luaInterpretor["KEY_X"] = GLFW_KEY_X;
	luaInterpretor["KEY_Y"] = GLFW_KEY_Y;
	luaInterpretor["KEY_Z"] = GLFW_KEY_Z;
	// up down left right
	luaInterpretor["KEY_RIGHT"] = GLFW_KEY_RIGHT;
	luaInterpretor["KEY_LEFT"] = GLFW_KEY_LEFT;
	luaInterpretor["KEY_DOWN"] = GLFW_KEY_DOWN;
	luaInterpretor["KEY_UP"] = GLFW_KEY_UP;
	// main keys
	luaInterpretor["KEY_ESCAPE"] = GLFW_KEY_ESCAPE;
	luaInterpretor["KEY_ENTER"] = GLFW_KEY_ENTER;
	luaInterpretor["KEY_TAB"] = GLFW_KEY_TAB;
	luaInterpretor["KEY_SPACE"] = GLFW_KEY_SPACE;
	luaInterpretor["KEY_PLUS"] = GLFW_KEY_EQUAL; // weird case
	luaInterpretor["KEY_MINUS"] = GLFW_KEY_MINUS;
	// function keys
	luaInterpretor["KEY_F1"] = GLFW_KEY_F1;
	luaInterpretor["KEY_F2"] = GLFW_KEY_F2;
	luaInterpretor["KEY_F3"] = GLFW_KEY_F3;
	luaInterpretor["KEY_F4"] = GLFW_KEY_F4;
	luaInterpretor["KEY_F5"] = GLFW_KEY_F5;
	luaInterpretor["KEY_F6"] = GLFW_KEY_F6;
	luaInterpretor["KEY_F7"] = GLFW_KEY_F7;
	luaInterpretor["KEY_F8"] = GLFW_KEY_F8;
	luaInterpretor["KEY_F9"] = GLFW_KEY_F9;
	luaInterpretor["KEY_F10"] = GLFW_KEY_F10;
	luaInterpretor["KEY_F11"] = GLFW_KEY_F11;
	luaInterpretor["KEY_F12"] = GLFW_KEY_F12;

	//===================//
	//  AUDIO CMP
	//===================//
	
	luaInterpretor.new_usertype<AudioComponent>(
		// AudioComponent is not allowed to be constructed
		"AudioComponent", sol::no_constructor,
		// AudioComponent Functions
		"Play", &AudioComponent::SetPlay,
		"Resume", &AudioComponent::SetResume,
		"Pause", &AudioComponent::SetPause,
		"Toggle", &AudioComponent::TogglePause,
		"SetVolume", &AudioComponent::SetVolume,
		"SetUp", &AudioComponent::SetUpAudio,
		"isPaused", &AudioComponent::isPaused,
		"isPlaying", &AudioComponent::isPlaying,
		"GetCurrentPosition", &AudioComponent::GetCurrentPosition,
		"SetCurrentPosition", &AudioComponent::SetCurrentPosition
	);

	// Set Master Volume
	luaInterpretor.set_function("SetMasterVolume", [&services](float volume)
		{
			services.GetAudioManager().SetMasterVolume(volume);
		});

	// Get Audio function
	luaInterpretor.set_function("GetAudio", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<AudioComponent>(identifier);
		});

	// Play Audio Direct
	luaInterpretor.set_function("PlayAudioOneShot", [&services](std::string audioFile, float volume)
		{
			if (services.GetAssetManager().HasSound(audioFile))
			{
				services.GetAudioManager().PlayAudioOneShot(services.GetAssetManager().GetSound(audioFile), volume);
			}
			else
			{
				Window::Console::Log("Lua Code Error: PlayAudioOneShot with an invalid audioFile");
			}
		});
	
	//===================//
	//  DATA CMP
	//===================//

	//luaInterpretor.new_usertype<DataComponent>(
	//	// DataComponent is not allowed to be constructed
	//	"DataComponent", sol::no_constructor,
	//	// Variables for DataComponent
	//	"value", &DataComponent::value
	//);
	//
	//// Get Data function
	//luaInterpretor.set_function("GetData", [&services](size_t identifier)
	//	{
	//		return services.GetGameObjectManager().GetComponent<DataComponent>(identifier);
	//	});
	
	luaInterpretor.set_function("GlobalDataExist", [&services](std::string const& key)
		{
			return services.GetScriptingManager().DataExist(key);
		});

	luaInterpretor.set_function("SetGlobalData", [&services](std::string const& key, Engine::ScriptingManager::GenericData const& data)
		{
			return services.GetScriptingManager().SetData(key, data);
		});

	luaInterpretor.set_function("GetGlobalData", [&services](std::string const& key)
		{
			return services.GetScriptingManager().GetData(key);
		});

	luaInterpretor.set_function("ClearGlobalData", [&services]()
		{
			services.GetScriptingManager().ClearAllData();
		});

	// Get the data from data component using \n and = as seperators
	luaInterpretor.set_function("GetObjectData", [&services, &luaInterpretor](size_t identifier)
		{
			sol::table paramTable = luaInterpretor.create_table();

			std::istringstream iss(services.GetGameObjectManager().GetComponent<DataComponent>(identifier).value);
			std::string line;
			while (std::getline(iss, line))
			{
				size_t equalPos = line.find('=');
				if (equalPos == std::string::npos) continue;

				std::string key = line.substr(0, equalPos);
				std::string value = line.substr(equalPos + 1);

				key.erase(0, key.find_first_not_of(" \t"));
				key.erase(key.find_last_not_of(" \t") + 1);
				value.erase(0, value.find_first_not_of(" \t"));
				value.erase(value.find_last_not_of(" \t") + 1);

				try 
				{
					if (value[0] == '{' && value[value.size() - 1] == '}') 
					{
						std::string arrayData = value.substr(1, value.size() - 2);

						std::vector<std::string> elements;
						std::string element;

						std::istringstream arrayDataStream(arrayData);	

						while (std::getline(arrayDataStream, element, ','))
						{
							// trim array element
							element.erase(0, element.find_first_not_of(" \t"));
							element.erase(element.find_last_not_of(" \t") + 1);
							elements.push_back(element);
						}

						paramTable[key] = elements;
					}
					else if (!value.empty() && std::all_of(value.begin(), value.end(), isdigit)) 
					{
						paramTable[key] = std::stoi(value);
					}
					else 
					{
						std::istringstream iss_value(value);
						float f;
						if ((iss_value >> f) && (iss_value.eof()))
						{
							paramTable[key] = std::stof(value);
						}
						else
						{
							paramTable[key] = value; // Assign as string if not numeric
						}
					}
				}
				catch (...) 
				{
					paramTable[key] = value; // Fallback in case of unexpected error
				}
			}
			return paramTable;
		});

	//===================//
	//  OBJECT MANAGEMENT
	//===================//

	// Create a prefab instance 
	luaInterpretor.set_function("CreateInstance", [&services](std::string const& instanceName)
		{
			return services.GetGameObjectManager().CreatePrefabInstance(instanceName);
		});

	// Create a prefab instance with params
	luaInterpretor.set_function("CreateInstanceWithParams", [&services](std::string const& instanceName, 
		Vector2D const& position, std::string const& layer)
		{
			GameObject newInstance = services.GetGameObjectManager().CreatePrefabInstance(instanceName);
			TransformComponent& transformComponent = services.GetGameObjectManager().GetComponent<TransformComponent>(newInstance);
			transformComponent.position = position;
			services.GetGameObjectManager().AddGameObjectToLayer(newInstance, layer);
			return newInstance;
		});

	// Create a clone of a object
	luaInterpretor.set_function("CreateClone", [&services](size_t identifier)
		{
			return services.GetGameObjectManager().CreateClone(identifier);
		});

	// Destroy the object
	luaInterpretor.set_function("DestroyObject", [&services](size_t identifier)
		{
			services.GetGameObjectManager().DestroyGameObject(identifier);
		});
	
	// Find a objectID by name
	luaInterpretor.set_function("FindObject", [&services](std::string const& name)
		{
			return services.GetGameObjectManager().FindGameObjectByName(name);
		});

	// Add a object to the layer
	luaInterpretor.set_function("AddObjectToLayer", [&services](size_t identifier, std::string const& name)
		{
			return services.GetGameObjectManager().AddGameObjectToLayer(identifier, name);
		});

	// Remove a object from a layer
	luaInterpretor.set_function("RemoveObjectFromLayer", [&services](size_t identifier, std::string const& name)
		{
			return services.GetGameObjectManager().RemoveGameObjectFromLayer(identifier, name);
		});

	// Remove a object from a layer
	luaInterpretor.set_function("RemoveFromAllLayers", [&services](size_t identifier)
		{
			return services.GetGameObjectManager().RemoveGameObjectFromAllLayers(identifier);
		});

	// Get all objects from the layer chosen
	luaInterpretor.set_function("GetObjectsFromLayer", [&services](std::string const& name)
		{
			return services.GetGameObjectManager().GetAllGameObjectsFromLayer(name);
		});

	//===================//
	//  RANDOMISER
	//===================//

	static std::random_device rd;
	static std::default_random_engine dre(rd());

	// Get random int number from a range
	luaInterpretor.set_function("RandomInt", [](int min, int max)
		{		
			std::uniform_int_distribution<int> dist(min, max);
			return dist(dre);
		});

	// Get random float number from a range
	luaInterpretor.set_function("Random", [](float min, float max)
		{
			std::uniform_real_distribution<float> dist(min, max);
			return dist(dre);
		});

	// Get a random vector from a range
	luaInterpretor.set_function("RandomVector2D", [](Vector2D min, Vector2D max)
		{
			// Ensure valid input (min should be less than max)
			if (min.x > max.x || min.y > max.y)
			{
				Window::Console::Log("Invalid rectangle bounds for random position generation");
				return Vector2D(0, 0);
			}

			// Random number generator setup
			std::uniform_real_distribution<float> xDist(min.x, max.x);
			std::uniform_real_distribution<float> yDist(min.y, max.y);

			// Generate and return value
			return Vector2D(xDist(dre), yDist(dre));
		});

	//===================//
	//  CAMERA
	//===================//

	// Get the position of the camera
	luaInterpretor.set_function("GetCameraPosition", [&services]()
		{
			size_t id = services.GetCameraManager().GetActiveCamera();
			if (services.GetGameObjectManager().IsGameObjectActive(id) &&
				services.GetGameObjectManager().IsComponentActive<TransformComponent>(id))
			{
				return services.GetGameObjectManager().GetComponent<TransformComponent>(id).position;
			}

			return Vector2D(Window::GLFWApplication::windowDefaultWidth / 2.0f, Window::GLFWApplication::windowDefaultHeight / 2.0f);
		});
	
	// Get the positioon of the UI camera
	luaInterpretor.set_function("GetUICameraPosition", [&services]()
		{
			size_t id = services.GetCameraManager().GetActiveCamera();
			if (services.GetGameObjectManager().IsGameObjectActive(id) &&
				services.GetGameObjectManager().IsComponentActive<TransformComponent>(id))
			{
				return services.GetGameObjectManager().GetComponent<TransformComponent>(id).position - 
					Vector2D(Window::GLFWApplication::windowDefaultWidth / 2.0f, Window::GLFWApplication::windowDefaultHeight / 2.0f);
			}

			return Vector2D(Window::GLFWApplication::windowDefaultWidth / 2.0f, Window::GLFWApplication::windowDefaultHeight / 2.0f);
		});

	//===================//
	//  EXTERN CALLS
	//===================//

	// Call external script function with a identifier
	luaInterpretor.set_function("CallExtern", [&services](std::string const& behaviourName, std::string const& functionName, size_t identifier)
		{
			services.GetScriptingManager().CallExtern(behaviourName, functionName, identifier);
		});

	// Call external script function with a identifier with params
	luaInterpretor.set_function("CallExternWithParams", [&services](std::string const& behaviourName, std::string const& functionName, size_t identifier, sol::table table)
		{
			services.GetScriptingManager().CallExternWithParams(behaviourName, functionName, identifier, table);
		});

	//===================//
	//  SCENE MANAGEMENT
	//===================//

	// Quit application
	luaInterpretor.set_function("QuitApplication", [&services]()
		{
			services.GetSceneManager().SetGameState(Engine::GameState::Stopping);
		});

	// Get the name of the current scene
	luaInterpretor.set_function("GetCurrentScene", [&services]()
		{
			return services.GetSceneManager().GetCurrentSceneName();
		});

	// Load a new scene
	luaInterpretor.set_function("LoadScene", [&services](std::string const& name)
		{
			try
			{
				services.GetSceneManager().SetScene(name);
				services.GetSceneManager().SetGameState(Engine::GameState::Loading);
			}
			catch (std::exception const& exception)
			{
				Window::Console::Log(exception.what());
			}
		});

	//===================//
	//  SYSTEM TIME
	//===================//

	// Get the delta time
	luaInterpretor.set_function("DeltaTime", []()
		{
			return static_cast<float>(Window::GLFWApplication::fixedDeltaTime);
		});

	// Get glfw time
	luaInterpretor.set_function("GLFWTime", []()
		{
			return static_cast<float>(glfwGetTime());
		});

	// deprecated, fixed delta time is the default
	// Get the fixed delta time
	//luaInterpretor.set_function("FixedDeltaTime", []()
	//	{
	//		return static_cast<float>(Window::GLFWApplication::fixedDeltaTime);
	//	});

	//===================//
	//  GLFW SETTINGS
	//===================//
	
	// Set the cursor to visible
	luaInterpretor.set_function("SetCursorVisible", [](bool active)
		{
			Window::GLFWApplication::SetCursorVisible(active);
		});

	// Set the applicaation to full screen
	luaInterpretor.set_function("SetFullscreen", []()
		{
			Window::GLFWApplication::SetFullscreen();
		});

	// Set the application to windowed screen
	luaInterpretor.set_function("SetWindowed", []()
		{
			Window::GLFWApplication::SetWindowed();
		});

	//===================//
	//  COLLISIONS
	//===================//

	// returns true if the point is in the box, false otherwise
	luaInterpretor.set_function("IsPointInBox", [](Vector2D const& point, Vector2D const& boxPosition, Vector2D const& boxSize)
		{
			Vector2D halfSize = boxSize * 0.5f;
			Vector2D bottomLeft = boxPosition - halfSize;
			Vector2D topRight = boxPosition + halfSize;
			return IsPointWithinAABB(point, bottomLeft, topRight);
		});


	luaInterpretor.set_function("IsPointInInteractableBox", [&services](Vector2D const& point, GameObject identifier)
		{
			auto aabbCheck = [](Vector2D const& point, Vector2D const& boxPosition, Vector2D const& boxSize) -> bool
				{
					Vector2D halfSize = boxSize * 0.5f;
					Vector2D bottomLeft = boxPosition - halfSize;
					Vector2D topRight = boxPosition + halfSize;
					return IsPointWithinAABB(point, bottomLeft, topRight);
				};

			TransformComponent& targetTransform = services.GetGameObjectManager().GetComponent<TransformComponent>(identifier);		
			if (aabbCheck(point, targetTransform.position, targetTransform.scale) == false) return false;

			std::string targetLayer = services.GetGameObjectManager().GetHighestRenderLayerFromGameObject(identifier);

			// initial flag to skip unnecessary checks
			bool startChecking = false;

			// ignore cursor layer
			for (size_t x{}; x < DEFAULT_RENDER_LAYERS.size() - 1; ++x)
			{
				if (targetLayer == DEFAULT_RENDER_LAYERS[x])
				{
					startChecking = true;
					continue;
				}

				if (startChecking == false) continue;

				for (GameObject id : services.GetGameObjectManager().GetAllGameObjectsFromLayer(DEFAULT_RENDER_LAYERS[x]))
				{
					TransformComponent& compareTransform = services.GetGameObjectManager().GetComponent<TransformComponent>(id);
					if (aabbCheck(point, compareTransform.position, compareTransform.scale) == true) return false;
				}
			}

			return true;
		});

	//===================//
	//  SPECIAL FUNCTIONS
	//===================//
	
	// Change behaviour by name
	luaInterpretor.set_function("ChangeBehaviour", [&services](size_t identifier, std::string behaviour)
		{
			services.GetGameObjectManager().GetComponent<LogicComponent>(identifier).behaviour = behaviour;
		});

	// Get behaviour name of object
	luaInterpretor.set_function("GetBehaviourName", [&services](size_t identifier)
		{
			return services.GetGameObjectManager().GetComponent<LogicComponent>(identifier).behaviour;
		});

	// Check if object is active
	luaInterpretor.set_function("IsObjectActive", [&services](size_t identifier)
		{
			return services.GetGameObjectManager().IsGameObjectActive(identifier);
		});

	// Returns the current fps of the application
	luaInterpretor.set_function("FPS", []()
		{
			return Window::GLFWApplication::fps;
		});
}