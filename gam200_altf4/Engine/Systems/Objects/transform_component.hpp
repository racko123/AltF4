/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       component.hpp
\author     
\brief      
\log        
*/
//========================================================================================//


// Header Guard
#ifndef __TRANSFORM_COMPONENT__ 
#define __TRANSFORM_COMPONENT__

//===================//
//  HEADERS
//===================//

// In
#include "../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class TransformComponent : public Component
	{
		public:
			TransformComponent() :
				parent_(nullptr), tag_(0), position_(), scale_(), rotation_(0) {}

			std::string Serialize() override 
			{ 
				return ""; 
			}

			void Deserialize(std::string const& data) 
			{ 
				UNREFERENCED_PARAMETER(data); 
			}

			TransformComponent const& GetParent() const 
			{ 
				if (parent_ == nullptr)
				{
					THROW_ERROR("No parent transform exist for this child transform.");
				}
				return *parent_; 
			}
			void SetParent(TransformComponent& parent) { parent_ = &parent; }

			size_t const GetTag() const { return tag_; }
			void SetTag(size_t tag) { tag_ = tag; }

			Vector2D const GetPosition() const { return position_; }
			void SetPosition(Vector2D position) { position_ = position; }

			Vector2D const GetWorldPosition() const { return position_; }

			Vector2D const GetScale() const { return scale_; }
			void SetScale(Vector2D scale) { scale_ = scale; }

			float const GetRotation() const { return rotation_; }
			void SetRotation(float rotation) { rotation_ = rotation; }

		private:
			TransformComponent* parent_;
			size_t tag_;
			Vector2D position_;
			Vector2D scale_;
			float rotation_;
	};
}

#endif