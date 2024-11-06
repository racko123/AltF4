#pragma once

#include "../../Precompiled/pch.hpp"
#include "font_loader.hpp"
#include "../Assets/shader_loader.hpp"
#include "../../Window/Application/glfw_application.hpp"

namespace Engine
{
	class PLACEHOLDER_TextRendering
	{
	public:
		static void DrawText(FontLoader const& font, std::string text, Color4D const& color, Shader& componentShader, float scale, Vector2D position)
		{
			componentShader.UseShaderProgram();

			// Set text color
			static GLint colorUniformLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "textColor");
			if (colorUniformLocation >= 0)
			{
				glUniform3f(colorUniformLocation, color.red, color.green, color.blue);
			}
			else
			{
				Window::Console::Log("Uniform variable doesn't exist!!!");
				std::exit(EXIT_FAILURE);
			}

			// Set projection matrix
			glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(Window::GLFWApplication::windowWidth),
				0.0f, static_cast<float>(Window::GLFWApplication::windowHeight));

			// Set projection matrix
			GLint projectionUniformLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "projection");
			if (projectionUniformLocation >= 0)
			{
				glUniformMatrix4fv(projectionUniformLocation, 1, GL_FALSE, glm::value_ptr(projection));
			}
			else
			{
				Window::Console::Log("Uniform variable 'projection' doesn't exist!!!");
				std::exit(EXIT_FAILURE);
			}

			glActiveTexture(GL_TEXTURE0);
			glBindVertexArray(font.VBO);

			for (char c : text)
			{
				auto it = font.characters_.find(c);
				if (it == font.characters_.end()) continue;
				Character const& ch = it->second;

				float xpos = position.x + ch.bearing.x * scale;
				float ypos = position.y - (ch.size.y - ch.bearing.y) * scale;

				float w = ch.size.x * scale;
				float h = ch.size.y * scale;

				// Update VBO for each character
				float vertices[6][4] = {
					{ xpos,     ypos + h,   0.0f, 0.0f },
					{ xpos,     ypos,       0.0f, 1.0f },
					{ xpos + w, ypos,       1.0f, 1.0f },

					{ xpos,     ypos + h,   0.0f, 0.0f },
					{ xpos + w, ypos,       1.0f, 1.0f },
					{ xpos + w, ypos + h,   1.0f, 0.0f }
				};

				glBindTexture(GL_TEXTURE_2D, ch.textureID);

				// Update content of VBO memory
				glBindBuffer(GL_ARRAY_BUFFER, font.VBO);
				glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
				glBindBuffer(GL_ARRAY_BUFFER, 0);

				// Render quad
				glDrawArrays(GL_TRIANGLES, 0, 6);

				position.x += (ch.advance >> 6) * scale; // Advance to next character
			}

			glBindVertexArray(0);
			glBindTexture(GL_TEXTURE_2D, 0);
		}
	};
}