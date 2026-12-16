///////////////////////////////////////////////////////////////////////////////
///
///	@file Graphics.h
/// 
/// @brief Declaration of graphics.cpp
///	
///	@Authors: Victor lee
///	Copyright 2024, Digipen Institute of Technology
///
///////////////////////////////////////////////////////////////////////////////

#pragma once //Makes sure this header is only included once
#ifndef _GRAPHICS_H_
#define _GRAPHICS_H_

////FILES
#include "System.h"
#include <InputHandler.h>
#include <FontSystem.h>
#include "AssetManager.h"
#include <ComponentList.h>
#include "Camera.h"
#include "Mesh.h"
#include "Terrain.h"
#include "MeshLoader.h"
#include "TextureLoader.h"
#include "ShaderProgram.h"
#include "Inventory.h"

#include "WindowConfigProperties.h"
#include "MeshProperties.h"
#include "TextProperties.h"
#include "Skybox.h"
#include "FoliageRenderer.h"
#include "PebbleRenderer.h"

extern Terrain      terrain;
extern const int    TerrainSize;
extern const float  TerrainScale;

namespace Framework
{
    class ImguiManager;
}

namespace Framework
{

    // ===========================================================================
    // FRUSTUM CULLING STRUCT
    // ===========================================================================
    struct Frustum
    {
        glm::vec4 planes[6]; // left, right, bottom, top, near, far

        void ExtractFromMatrix(const glm::mat4& viewProj);
        bool IsBoxVisible(const glm::vec3& center, const glm::vec3& halfExtents) const;
    };
    struct CachedEntityLists
    {
        std::vector<Entity> meshEntities;
        std::vector<Entity> skinnedEntities;
        std::vector<Entity> uiEntities;
        std::vector<Entity> textEntities;
        std::vector<Entity> lightEntities;
        std::vector<Entity> transparentEntities;
        bool isDirty = true;

        void MarkDirty() { isDirty = true; }
    };
    class Graphics : public ISystem
    {



    public:
        Graphics();
        ~Graphics();

        void Initialize() override;

        void Update(float deltaTime) override;
        UpdateStage GetUpdateStage() const override { return UpdateStage::Frame; } // render once per frame
        std::string GetName() override;

        // Set to false to disable VSync (then CoreEngine's manual frame cap becomes the limiter).
        static constexpr bool kEnableVSync = true;

        static GLuint CreateFramebuffer(int width, int height, GLuint& texture, GLuint& rbo_fb);
        void RequestPickUV(float u, float v); //main viewport (0)
        void RequestPickUVSecondary(float u, float v);  // secondary viewport (1)
        void SetPickViewIndex(int index);

        ////linking
        //GraphicsWindows* graphicWindows;
        //InputHandler* InputHandlerInstance;
        //FontSystem fontSystem; // Define the instance

        //Getter for windows for external systems.
        GLFWwindow* GetWindow();

        void SetImguiManager(ImguiManager* manager);

        Camera* getCamera();

        void MoveCameraFromLua(const std::string& dir, float dt, bool groundMode);
        void NudgeLightFromLua(const std::string& axis, float amount);
        void ToggleMainLightFromLua();
        void SetHDRFromLua(float value);
        void SetBloomFromLua(float value);
        void SetGroundModeFromLua(bool gm);
        bool GetGroundModeFromLua() const;
        void SetScriptControlEnabled(bool on);
        bool IsScriptControlEnabled() const;

        int  ConsumeLastPickedId();
        void SetLookAtHighlightedId(int id);
        glm::mat4 GetViewMatrix(int viewIdx) const;
        glm::mat4 GetProjectionMatrix(int viewIdx, float w, float h) const;
        Camera* GetCameraByIndex(int viewIdx);
        void OnResize(int w, int h);

        // To allow cam to move again when swap
        void SetGroundMode(bool state);

        void SetMouseTargetView(int view) { m_mouseTargetView = (view <= 0) ? 0 : 1; }

        // Render resolution override. The editor sets this to the Main Viewport panel's pixel size so the views are
        // rendered at the size they are shown, not at the size of the whole window. Pass w <= 0 or h <= 0 to go back
        // to following the window size (game-only view).
        void SetRenderSizeOverride(int w, int h) { m_renderOverrideW = w; m_renderOverrideH = h; }
        int  GetMouseTargetView() const;
        void CaptureMouse(bool on);

        // Static flag so we can access it anywhere without an instance
        static bool s_RenderDebugColliders;


        //global assecs for systems
        static Graphics* GetInstance() { return s_instance; }

        //Function called by Lua to lock/unlock
        void SetCameraRotationEnabled(bool enabled);
        bool IsCameraRotationEnabled() const;

        //HOTBAR
        void DrawUIRect(const glm::vec2& pos, const glm::vec2& size, const glm::vec3& color, float alpha);
        GLuint GetOrLoadIconTex(const char* path);
        GLuint GetOrLoadIconTexFromItemId(int itemId);

        struct UIRect
        {
            float x = 0, y = 0, w = 0, h = 0;
            bool  valid = false;
        };

        const UIRect& GetBackpackPanelRect() const { return mBackpackPanelRect; }

        Skybox* getSkybox() {
            return &m_skybox;
        }

        float GetGamma() const { return m_gamma; }
        void SetGamma(float g) { m_gamma = glm::clamp(g, 0.1f, 5.0f); }

    private:

        static Graphics* s_instance;
        bool m_cameraRotationEnabled = true;

        static void framebuffer_size_callback(GLFWwindow*, int, int);

        glm::vec2 pendingPickUV0{ -1.f, -1.f };  // main viewport
        glm::vec2 pendingPickUV1{ -1.f, -1.f };  // secondary viewport
        int pickViewIndex = 0; // 0 = Grounded, 1 = debug
        void process_input(float dt);
        void renderQuad();
        void RenderViewToFramebuffer(Camera& viewCam, GLuint imguiTargetFBO,
            int screenW, int screenH, int viewIndex);

        bool scriptControl_ = false;
        int m_mouseTargetView = 0; // 0 = main/game view, 1 = secondary/scene view
        // window & timing
        GLFWwindow* window = nullptr;
        float lastTime = 0.0f;

        // camera & movement
        Camera camera{ {0.f, 1.f, 3.f} };
        static bool mouseCaptured;
        static bool groundMode;

        enum class CameraMode
        {
            Scene,
            Game
        };

        Camera sceneCamera{ {0.f, 3.f, 8.f} }; // Free-fly editor camera
        Camera gameCamera{ {-33, 7.631, 14} }; // Gameplay camera
        CameraMode activeCameraMode = CameraMode::Game;
        // Camera& cam = GetActiveCamera();

        Camera& GetActiveCamera()
        {
            return (activeCameraMode == CameraMode::Scene) ? sceneCamera : gameCamera;
        }
        void SetCameraMode(CameraMode mode) { activeCameraMode = mode; }
        CameraMode GetCameraMode() const { return activeCameraMode; }

        // ========================== //
        //   END OF CAMERA FUNCTIONS //

        // scene content
        //Terrain terrain{ 128, 1.0f };
        Mesh cube;
        Mesh cone;
        Mesh plane;
        Mesh cylinder;
        Mesh triangle;
        MeshProperties mesh;
        GLuint tex = 0;

        //INSTANCING DECLARATIONS BELOW
        //sky
        Skybox m_skybox;

        //START OF FOLIAGES
        Mesh m_foliageMesh;           // The mesh data (e.g., a simple cylinder)
        FoliageRenderer* m_treeRenderer = nullptr; // The instancing renderer
        FoliageRenderer* m_leafRenderer = nullptr; // The instancing renderer

        std::vector<glm::mat4> leafTransforms;
        std::vector<glm::vec2> leafScales;

        Mesh* leafQuad = nullptr;
        GLuint leafTexture = 0;
        GLuint instanceVBOLeaves = 0;

        Mesh m_grassMesh;
        FoliageRenderer* m_grassRenderer = nullptr;
        unsigned int m_grassTextureID = 0;
        unsigned int m_treeTextureID = 0;
        unsigned int grassTextureID = 0;
        //END OF FOLIAGES

        //PARTICLE (JASPER)
        FoliageRenderer* m_particlePixelRenderer = nullptr;
        unsigned int m_particleTextureID = 0;

        //pebbles
        Framework::MeshProperties m_pebbleMesh;
        GLuint pebbleTextureID;
        PebbleRenderer* m_pebbleRenderer = nullptr;

        //TREES / OTHERS
        Framework::MeshProperties m_pineMesh;
        GLuint pineTextureID;
        PebbleRenderer* m_pineRenderer = nullptr;

        //END OF INSTANCING DECLARATION

        // shaders
        ShaderProgram terrainShader{ "Assets/shaders/terrainvert.glsl", "Assets/shaders/terrainfrag.glsl" };
        ShaderProgram meshShader{ "Assets/shaders/meshvert.glsl", "Assets/shaders/meshfrag.glsl" };
        ShaderProgram blurShader{ "Assets/shaders/postprocess.glsl", "Assets/shaders/blur.glsl" };
        ShaderProgram finalShader{ "Assets/shaders/postprocess.glsl", "Assets/shaders/final.glsl" };
        ShaderProgram debugShader{ "Assets/shaders/debugVertexShader.glsl", "Assets/shaders/debugFragmentShader.glsl" };
        ShaderProgram skinnedShader{ "Assets/shaders/SkinnedVert.glsl", "Assets/shaders/meshfrag.glsl" };
        ShaderProgram shadowShader{ "Assets/shaders/shadowvert.glsl", "Assets/shaders/shadowfrag.glsl" };
        ShaderProgram pointShadowShader{ "Assets/shaders/point_shadow_vert.glsl", "Assets/shaders/point_shadow_frag.glsl" };
        ShaderProgram skinnedPointShadowShader{
            "Assets/shaders/SkinnedPointShadowVert.glsl",
            "Assets/shaders/point_shadow_frag.glsl"
        };        ShaderProgram uiShader{ "Assets/shaders/Shader2dvert.glsl", "Assets/shaders/Shader2dfrag.glsl" };
        //shadow
        GLuint m_shadowFBO = 0;
        GLuint m_shadowDepthTexture = 0;
        glm::mat4 m_lightSpaceMatrix;
        const unsigned int SHADOW_WIDTH = 2048, SHADOW_HEIGHT = 2048;
        const unsigned int MAX_POINT_LIGHTS = 16;
        const unsigned int MAX_SPOT_LIGHTS = 4;

        // ADD HDR & BLOOM VARIABLES + GAMMA (NEW)
        float hdrExposure = 1.0f;
        float bloomStrength = 1.0f;
        float m_gamma = 2.2f;  // 2.2 = standard gamma (neutral for UI and 3D)

        GLuint hdrFBO = 0;
        GLuint colorBuffer = 0;
        GLuint rboDepth = 0;

        GLuint pingpongFBO[2] = { 0, 0 };
        GLuint pingpongColorbuffers[2] = { 0, 0 };

        GLuint quadVAO = 0;
        GLuint quadVBO = 0;

        GLuint m_debugVao = 0;
        GLuint m_debugVbo = 0;

        ImguiManager* m_imguiManager = nullptr;
        // jay objpick
        GLuint pickFBO[2] = { 0,0 };
        GLuint pickColor[2] = { 0,0 };   // GL_RGB8 color IDs
        GLuint pickDepth[2] = { 0,0 };   // GL_DEPTH24 (shared per FBO)
        int    pickWrite = 0;                // current we render into
        int    pickRead = 1;                // previous we read from
        ShaderProgram pickShader{ "Assets/shaders/pickvert.glsl", "Assets/shaders/pickfrag.glsl" };
        glm::vec2 pendingPickUV = { -1.0f,-1.0f };
        int lastPickedId = -1;
        int mLookAtHighlightedId = -1;

        std::map<DebugShapeType, Mesh*> m_debugMeshes;

        //draw debug shapes
        void DrawDebugBox(const TransformComponent& transform, const glm::vec3& color);
        // Draws a wireframe sphere using the transform's position and scale as radius
        void DrawDebugMesh(Mesh* mesh, const glm::vec3& color, const glm::mat4& model, const glm::mat4& projection, const glm::mat4& view);

        // Add these new members for the FPS counter
        double m_fpsLastTime;
        int m_frameCount;

        // For screen resizing
        int m_fbW = 0, m_fbH = 0;      // current render size (window framebuffer)
        int m_pickW = 0, m_pickH = 0;  // current size for pick FBOs

        void GatherLights(
            DirectionalLightCPU& outSun,
            bool& outHasSun,
            std::vector<PointLightCPU>& outPointLights,
            std::vector<SpotLightCPU>& outSpotLights);

        void InitializeFramebuffers(int width, int height);

        void RenderView(
            Camera& cam,
            int viewIndex,
            int width, int height,
            const DirectionalLightCPU& sun, bool hasSun,
            const std::vector<PointLightCPU>& points,
            const std::vector<SpotLightCPU>& spots
        );

        // Add these variables
        bool m_resizePending = false;
        int m_renderOverrideW = 0;   // 0 = follow the window
        int m_renderOverrideH = 0;
        int m_newWidth = 0;
        int m_newHeight = 0;

        GLuint m_WhiteTex = 0; // 1x1 white for solid-colored rects

        // helpers
        //std::array<x, 10> HotbarSlot{};
        void DrawHotbar(int screenW, int screenH);
        void DrawUISprite(GLuint tex, const glm::vec2& pos, const glm::vec2& size, float alpha = 1.0f);
        static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

        void DrawBackpack(int screenW, int screenH);
        void HandleBackpackDragDrop(int screenW, int screenH);
        UIRect mBackpackPanelRect;



        // ===========================================================================
        // FRUSTUM CULLING MEMBERS
        // ===========================================================================
        Frustum m_frustum;
        std::vector<Entity> m_visibleEntities;
        void PerformFrustumCulling(const Camera& cam, float screenW, float screenH);

        CachedEntityLists m_cachedEntities;
        std::unordered_map<Entity, glm::mat4> m_frameModelMatrices;
        void BuildFrameModelMatrices();
        void RebuildEntityCache();

    };
}
#endif // !_GRAPHICS_H_