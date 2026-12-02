#include "Graphics/Renderer.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cstdint>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>

#include "stb_image.h"

namespace Engine
{
    namespace
    {
        constexpr const char* VertexShaderPath{ "Engine/src/graphics/shaders/VertexShader.glsl" };
        constexpr const char* FragmentShaderPath{ "Engine/src/graphics/shaders/FragmentShader.glsl" };

        // Deleter for stb_image, makes sure that the images memory is freed
        // even if an exception is thrown.
        struct StbiDeleter
        {
            void operator()(unsigned char* data) const noexcept { stbi_image_free(data); }
        };
        using ImageData = std::unique_ptr<unsigned char, StbiDeleter>;

        void SetNearestClampParameters()
        {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // secalhar ter uma variavel pra trucar de linear pra nearest
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // nem todos os jogos usam pixelart pura e em alguns n ter hard pixels é melhor
        }
    }

    Renderer::Renderer()
    {
        try
        {
            stbi_set_flip_vertically_on_load(true);

            InitGeometry();
            InitWhiteTexture();
            InitShaders();

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }
        catch (...)
        {
            Destroy();
            throw;
        }
    }

    Renderer::~Renderer()
    {
        Destroy();
    }

    void Renderer::Destroy() noexcept
    {
        for (const auto& [key, textureId] : textureCache)
        {
            if (textureId != 0)
                glDeleteTextures(1, &textureId);
        }
        textureCache.clear();

        // deletes each object but only if it as an id difrent from 0 because the constructor can 
        // fail while running and some iDs are already 0 in that situation
        if (whiteTexture)  glDeleteTextures(1, &whiteTexture);
        if (indexBuffer)   glDeleteBuffers(1, &indexBuffer);
        if (vertexBuffer)  glDeleteBuffers(1, &vertexBuffer);
        if (vertexArray)   glDeleteVertexArrays(1, &vertexArray);
        if (shaderProgram) glDeleteProgram(shaderProgram);

        whiteTexture = indexBuffer = vertexBuffer = vertexArray = shaderProgram = 0;
    }

    void Renderer::InitGeometry()
    {
        const float vertices[]{
            // positions       // Uvs
            -0.5f, -0.5f,     0.0f, 0.0f, // bottom left
             0.5f, -0.5f,     1.0f, 0.0f, // bottom right
             0.5f,  0.5f,     1.0f, 1.0f, // top right
            -0.5f,  0.5f,     0.0f, 1.0f  // top left
        };

        const unsigned int indices[]{
            0, 1, 2, // first triangle
            2, 3, 0  // second triangle
        };

        constexpr GLsizei vertexStride{ 4 * sizeof(float) };

        glGenVertexArrays(1, &vertexArray);
        glBindVertexArray(vertexArray);

        glGenBuffers(1, &vertexBuffer);
        glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glGenBuffers(1, &indexBuffer);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
        
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, vertexStride, reinterpret_cast<void*>(0));
        glEnableVertexAttribArray(0);
        
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, vertexStride, reinterpret_cast<void*>(2 * sizeof(float)));
        glEnableVertexAttribArray(1);
    }

    void Renderer::InitWhiteTexture()
    {
        const std::uint32_t whitePixel{ 0xFFFFFFFF };

        glGenTextures(1, &whiteTexture);
        glBindTexture(GL_TEXTURE_2D, whiteTexture);
        
        SetNearestClampParameters();

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &whitePixel);
    }

    unsigned int Renderer::CompileShader(unsigned int shaderType, const std::string& filePath)
    {
        std::ifstream file{ filePath, std::ios::in | std::ios::binary };

        if (!file)
            throw std::runtime_error("Failed to open shader file: " + filePath);

        std::ostringstream fileContents{};
        fileContents << file.rdbuf();

        const std::string sourceCode{ fileContents.str() };
        const char* sourceCString{ sourceCode.c_str() };

        const GLuint shader{ glCreateShader(shaderType) };
        glShaderSource(shader, 1, &sourceCString, nullptr);
        glCompileShader(shader);

        GLint compileSucceeded{ 0 };
        glGetShaderiv(shader, GL_COMPILE_STATUS, &compileSucceeded);

        if (!compileSucceeded)
        {
            char errorLog[512]{};
            glGetShaderInfoLog(shader, sizeof(errorLog), nullptr, errorLog);
            glDeleteShader(shader);

            throw std::runtime_error("Shader compilation failed (" + filePath + "): " + errorLog);
        }

        return shader;
    }

    void Renderer::InitShaders()
    {
        const GLuint vertexShader{ CompileShader(GL_VERTEX_SHADER, VertexShaderPath) };

        GLuint fragmentShader{ 0 };
        try
        {
            fragmentShader = CompileShader(GL_FRAGMENT_SHADER, FragmentShaderPath);
        }
        catch (...)
        {
            glDeleteShader(vertexShader);
            throw;
        }

        shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, vertexShader);
        glAttachShader(shaderProgram, fragmentShader);
        glLinkProgram(shaderProgram);
        
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        GLint linkSucceeded{ 0 };
        glGetProgramiv(shaderProgram, GL_LINK_STATUS, &linkSucceeded);

        if (!linkSucceeded)
        {
            char errorLog[512]{};
            glGetProgramInfoLog(shaderProgram, sizeof(errorLog), nullptr, errorLog);
            
            throw std::runtime_error(std::string("Shader program linking failed: ") + errorLog);
        }

        glUseProgram(shaderProgram);

        transformLocation      = glGetUniformLocation(shaderProgram, "u_Transform");
        colorLocation          = glGetUniformLocation(shaderProgram, "u_Color");
        uvOffsetLocation       = glGetUniformLocation(shaderProgram, "u_UVOffset");
        uvScaleLocation        = glGetUniformLocation(shaderProgram, "u_UVScale");
        viewProjectionLocation = glGetUniformLocation(shaderProgram, "u_ViewProjection");
        
        glUniform1i(glGetUniformLocation(shaderProgram, "u_Texture"), 0);
    }
    std::string Renderer::MakeTextureKey(const std::string& texturePath, bool useMagentaColorKey)
    {
        // The same image with and wighout colorkey are separate images
        return texturePath + (useMagentaColorKey ? "|colorkey" : "|plain");
    }


    unsigned int Renderer::GetOrLoadTexture(const std::string& texturePath, bool useMagentaColorKey)
    {
        const std::string cacheKey{ MakeTextureKey(texturePath, useMagentaColorKey) };

        if (const auto cached{ textureCache.find(cacheKey) }; cached != textureCache.end())
            return cached->second;

        int imageWidth{ 0 };
        int imageHeight{ 0 };
        int originalChannelCount{ 0 };

        ImageData pixels{ stbi_load(texturePath.c_str(), &imageWidth, &imageHeight, &originalChannelCount, STBI_rgb_alpha) };

        if (!pixels)
            throw std::runtime_error("Failed to load texture: " + texturePath);

        if (useMagentaColorKey)
        {
            const int pixelCount{ imageWidth * imageHeight };

            for (int i{ 0 }; i < pixelCount; ++i)
            {
                unsigned char* pixel{ &pixels.get()[i * 4] };

                const bool isMagenta{ pixel[0] >= 250 && pixel[1] <= 5 && pixel[2] >= 250 };
                if (isMagenta)
                    pixel[0] = pixel[1] = pixel[2] = pixel[3] = 0;
            }
        }

        GLuint textureId{ 0 };
        glGenTextures(1, &textureId);
        glBindTexture(GL_TEXTURE_2D, textureId);

        SetNearestClampParameters();

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, imageWidth, imageHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.get());

        textureCache.emplace(cacheKey, textureId);
        return textureId;
    }

    void Renderer::LoadTexture(const std::string& texturePath, bool useMagentaColorKey)
    {
        if (texturePath.empty())
            return;

        GetOrLoadTexture(texturePath, useMagentaColorKey);
    }

    void Renderer::Clear(float red, float green, float blue, float alpha)
    {
        glClearColor(red, green, blue, alpha);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void Renderer::SetView(float viewWidth, float viewHeight)
    {
        const glm::mat4 projection{ glm::ortho(0.0f, viewWidth, 0.0f, viewHeight, -1.0f, 1.0f) };

        glUseProgram(shaderProgram);
        glUniformMatrix4fv(viewProjectionLocation, 1, GL_FALSE, glm::value_ptr(projection));
    }

    void Renderer::Render(const SpriteDrawData& sprite)
    {
        unsigned int textureId{ whiteTexture };

        if (!sprite.texturePath.empty())
            textureId = GetOrLoadTexture(sprite.texturePath, sprite.useMagentaColorKey);

        glUseProgram(shaderProgram);

        // Order: translate - rotate - scale
        glm::mat4 transform{ glm::translate(glm::mat4(1.0f), glm::vec3(sprite.position, 0.0f)) };

        if (sprite.rotationDegrees != 0.0f)
            transform = glm::rotate(transform, glm::radians(sprite.rotationDegrees), glm::vec3(0.0f, 0.0f, 1.0f));

        transform = glm::scale(transform, glm::vec3(sprite.size, 1.0f));

        const int columns{ std::max(sprite.columnCount, 1) };
        const int rows{ std::max(sprite.rowCount, 1) };

        const int column{ sprite.frame % columns };
        const int row{ (sprite.frame / columns) % rows };

        const glm::vec2 uvScale{ 1.0f / columns, 1.0f / rows };
        
        const glm::vec2 uvOffset{ column * uvScale.x, 1.0f - (row + 1) * uvScale.y };

        glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
        glUniform4fv(colorLocation, 1, glm::value_ptr(sprite.tint));
        glUniform2fv(uvOffsetLocation, 1, glm::value_ptr(uvOffset));
        glUniform2fv(uvScaleLocation, 1, glm::value_ptr(uvScale));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureId);

        glBindVertexArray(vertexArray);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    }
}