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

    void FontManager::RenderText(FontLoader* currentFont, TextComponent& textComponent, Vector2D position, float scale)
    {
        float heightMultiplier = static_cast<float>(Window::GLFWApplication::windowHeight) / Window::GLFWApplication::windowDefaultHeight;
        scale *= heightMultiplier;
		Vector2D newPosition = position;
        newPosition.x += (Window::GLFWApplication::windowWidth - Window::GLFWApplication::windowDefaultWidth) / 2.0f;
        newPosition.y += (Window::GLFWApplication::windowHeight - Window::GLFWApplication::windowDefaultHeight) / 2.0f;

		// to find center of text
		float textWidth{ 0.f };
		float textHeight{ 0.f };

		for (char c : textComponent.textContent)
		{
			Character ch = currentFont->characters.at(c);
			textWidth += (ch.advance >> 6) * scale;
            textHeight = std::max(textHeight, static_cast<float>(ch.size.y) * scale);
		}

        newPosition.y -= textHeight * (heightMultiplier - 1.0f);

		glActiveTexture(GL_TEXTURE0);
		glBindVertexArray(FontManager::textVAO);

		for (char c : textComponent.textContent)
		{
			Character ch = currentFont->characters.at(c);

			if (ch.textureID == 0) 
			{
				THROW_ERROR("Invalid texture ID for character: " + c);
			}

            // set the bearing offsets
            float xpos{ ch.bearing.x * scale };
            float ypos{ (ch.size.y - ch.bearing.y) * scale };
            switch (textComponent.textAlignment)
            {
                case TextAlignment::TopLeft:
                    // Top-left: Position text at the starting point
                    xpos += newPosition.x;
                    ypos += newPosition.y;
                    break;

                case TextAlignment::TopRight:
                    // Top-right: Position text based on the width of the text
                    xpos += newPosition.x - textWidth;
                    ypos += newPosition.y;
                    break;

                default:
                case TextAlignment::Center:
                    // Center: Position text so it's centered at newPosition
                    xpos += newPosition.x - textWidth / 2.0f;
                    ypos += newPosition.y + textHeight / 2.0f;
                    break;

                case TextAlignment::BottomLeft:
                    // Bottom-left: Position text at the bottom-left corner
                    xpos += newPosition.x;
                    ypos += newPosition.y + textHeight;
                    break;

                case TextAlignment::BottomRight:
                    // Bottom-right: Position text based on both the width and height
                    xpos += newPosition.x - textWidth;
                    ypos += newPosition.y + textHeight;
                    break;

                case TextAlignment::MiddleLeft:
                    // Middle-left: Position text so it’s vertically centered but aligned to the left
                    xpos += newPosition.x;
                    ypos += newPosition.y + textHeight / 2.0f;
                    break;

                case TextAlignment::MiddleRight:
                    // Middle-right: Position text so it’s vertically centered but aligned to the right
                    xpos += newPosition.x - textWidth;
                    ypos += newPosition.y + textHeight / 2.0f;
                    break;
            }



            // Apply scale to the character's width and height
            float w = ch.size.x * scale;
            float h = ch.size.y * scale;
           
            // Calculate the normalized position (to OpenGL's [-1, 1] coordinate space)
            float normalizedX = (xpos / Window::GLFWApplication::windowWidth) * 2.0f - 1.0f;
            float normalizedY = 1.0f - (ypos / Window::GLFWApplication::windowHeight) * 2.0f;
            float normalizedW = w / Window::GLFWApplication::windowWidth * 2.0f;
            float normalizedH = h / Window::GLFWApplication::windowHeight * 2.0f;

            // Update the vertices for this character
            float vertices[6][4] =
            {
                { normalizedX, (normalizedY + normalizedH), 0.0f, 0.0f },  // top-left
                { normalizedX, normalizedY, 0.0f, 1.0f },                  // bottom-left
                { (normalizedX + normalizedW), normalizedY, 1.0f, 1.0f },  // bottom-right

                { normalizedX, (normalizedY + normalizedH), 0.0f, 0.0f },  // top-left
                { (normalizedX + normalizedW), normalizedY, 1.0f, 1.0f },  // bottom-right
                { (normalizedX + normalizedW), (normalizedY + normalizedH), 1.0f, 0.0f }  // top-right
            };

			// Render glyph texture over quad
			glBindTexture(GL_TEXTURE_2D, ch.textureID);

			//float testVertices[6][4] = 
			//{
			//	{0.0f, 0.5f, 0.0f, 0.0f},
			//	{0.0f, 0.0f, 0.0f, 1.0f},
			//	{0.5f, 0.0f, 1.0f, 1.0f},
			//	{0.0f, 0.5f, 0.0f, 0.0f},
			//	{0.5f, 0.0f, 1.0f, 1.0f},
			//	{0.5f, 0.5f, 1.0f, 0.0f}
			//};

			// Update content of VBO memory
			glBindBuffer(GL_ARRAY_BUFFER, FontManager::textVBO);
			glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // Update VBO
			glBindBuffer(GL_ARRAY_BUFFER, 0);

			// Render quad
			glDrawArrays(GL_TRIANGLES, 0, 6);

			// Advance cursor for the next glyph
			newPosition.x += (ch.advance >> 6) * scale; // Bitshift by 6 to convert from 1/64 pixels to pixels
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
