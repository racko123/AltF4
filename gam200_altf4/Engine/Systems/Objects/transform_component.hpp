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

		public:
			TransformComponent const& GetParent() const 
			{ 
				if (parent_ == nullptr)
				{
					THROW_ERROR("No parent transform exist for this child transform.");
				}
				return *parent_; 
			}

			void SetParent(TransformComponent& parent) { parent_ = &parent; }

			size_t tag_;
			Vector2D position_;
			Vector2D scale_;
			float rotation_;

		private:
			TransformComponent* parent_;	
	};
}

#endif