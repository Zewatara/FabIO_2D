#pragma once

#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

namespace Engine
{
    struct SpriteDrawData
    {
        std::string texturePath{};

        glm::vec2 position{ 0.0f, 0.0f };
        glm::vec2 size{ 1.0f, 1.0f };
        float rotationDegrees{ 0.0f };

        int columnCount{ 1 };
        int rowCount{ 1 };
        int frame{ 0 };

        glm::vec4 tint{ 1.0f, 1.0f, 1.0f, 1.0f };

        bool useMagentaColorKey{ true };
    };

    class Renderer
    {
    public:
        Renderer();
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;
        Renderer(Renderer&&) = delete;
        Renderer& operator=(Renderer&&) = delete;
        
        void LoadTexture(const std::string& texturePath, bool useMagentaColorKey);

        void Clear(float red = 0.05f, float green = 0.05f, float blue = 0.1f, float alpha = 1.0f);

        void SetView(float viewWidth, float viewHeight);

        void Render(const SpriteDrawData& sprite);

    private:
        void InitGeometry();
        void InitWhiteTexture();
        void InitShaders();
        void Destroy() noexcept;
        
        virtual void EngineRender(Renderer& renderer) { (void)renderer; }

        static unsigned int CompileShader(unsigned int shaderType, const std::string& filePath);
        static std::string MakeTextureKey(const std::string& texturePath, bool useMagentaColorKey);
        
        //retuns the opengl Texture ID if its already loaded in the Gpu
        unsigned int GetOrLoadTexture(const std::string& texturePath, bool useMagentaColorKey);

        unsigned int shaderProgram{ 0 };
        unsigned int vertexArray{ 0 };
        unsigned int vertexBuffer{ 0 };
        unsigned int indexBuffer{ 0 };
        unsigned int whiteTexture{ 0 };
        
        int transformLocation{ -1 };
        int colorLocation{ -1 };
        int uvOffsetLocation{ -1 };
        int uvScaleLocation{ -1 };
        int viewProjectionLocation{ -1 };
        
        std::unordered_map<std::string, unsigned int> textureCache{};
    };
}