/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
@file    	font_loader.cpp
@author  	Ang Jing Ting (a.jingting@digipen.edu)
@brief    	This file contains function defitions for functions that will
            deal with loading font files.
@log		31/10/2024 - Created file
*//*__________________________________________________________________________*/

//===================//
//  HEADERS
//===================//

// Main header
#include "font_manager.hpp"

// Font loader reference
#include "font_loader.hpp"

namespace Engine
{
    FontManager::FontManager()
    {
        // set up text VAO and VBO
        glCreateVertexArrays(1, &textVAO);
        glCreateBuffers(1, &textVBO);

        // Bind and set up VAO/VBO
        glBindVertexArray(textVAO);
        glBindBuffer(GL_ARRAY_BUFFER, textVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }

    void FontManager::RenderText(FontLoader* currentFont, const std::string& text, Vector2D& position, const Vector2D& scale)
    {
		// to find center of text
		float textWidth{ 0.f };
		float textHeight{ 0.f };

		for (char c : text)
		{
			Character ch = currentFont->characters.at(c);
			textWidth += (ch.advance >> 6) * scale.x;
			textHeight = std::max(textHeight, static_cast<float>(ch.size.y) * scale.y);
		}

		float centerX = position.x + textWidth / 2.0f;
		float centerY = Window::GLFWApplication::windowHeight - (position.y + textHeight / 2.0f);

		glActiveTexture(GL_TEXTURE0);
		glBindVertexArray(FontManager::textVAO);

		for (char c : text) {
			Character ch = currentFont->characters.at(c);

			if (ch.textureID == 0) 
			{
				THROW_ERROR("Invalid texture ID for character: " + c);
			}

			// Calculate character positions
			float xpos = (ch.bearing.x * scale.x) + centerX - (textWidth / 2.0f);
			float ypos = (ch.bearing.y * scale.y) + centerY - (textHeight / 2.0f);

			float w = ch.size.x * scale.x;
			float h = ch.size.y * scale.y;

			// Update VBO for each character
			float vertices[6][4] = {
				{ xpos,     ypos + h,   0.0f, 0.0f },
				{ xpos,     ypos,       0.0f, 1.0f },
				{ xpos + w, ypos,       1.0f, 1.0f },

				{ xpos,     ypos + h,   0.0f, 0.0f },
				{ xpos + w, ypos,       1.0f, 1.0f },
				{ xpos + w, ypos + h,   1.0f, 0.0f }
			};

			// Render glyph texture over quad
			glBindTexture(GL_TEXTURE_2D, ch.textureID);

			// Update content of VBO memory
			glBindBuffer(GL_ARRAY_BUFFER, FontManager::textVBO);
			glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // Update VBO
			glBindBuffer(GL_ARRAY_BUFFER, 0);

			// Render quad
			glDrawArrays(GL_TRIANGLES, 0, 6);

			// Advance cursor for the next glyph
			position.x += (ch.advance >> 6) * scale.x; // Bitshift by 6 to convert from 1/64 pixels to pixels
		}

		glBindVertexArray(0);
		glBindTexture(GL_TEXTURE_2D, 0);
    }

    //void FontManager::LoadFonts(const std::string& fontName, unsigned int fontSize)
    //{
    //    std::string fontPath = std::filesystem::current_path().string() + "/Assets/Fonts/" + fontName + ".ttf";
    //    auto newFont = std::make_unique<FontLoader>();
    //    newFont->LoadFont(fontPath, fontSize);

    //    Window::Console::Log("Loaded Font File: " + fontName);

    //    fonts.emplace(fontName, std::move(newFont));
    //}

    //FontLoader* FontManager::getFont(const std::string& fontName) {
    //    auto it = fonts.find(fontName);
    //    if (it != fonts.end()) {
    //        return it->second.get();
    //    }
    //    std::cerr << "ERROR: Font '" << fontName << "' not found." << std::endl;
    //    return nullptr;
    //}

}//end of namespace Engine
