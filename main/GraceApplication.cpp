//
// Created by Ababei Tudor Alexandru on 28.08.2026.
//

#include "GraceApplication.h"
#include <chrono>

namespace GRACE
{
    GraceApplication::~GraceApplication() {}

    int GraceApplication::Run(int argc, const char** argv) {
        if (!commandLine.ProcessCommandLine(argc, argv, DevType ))
            return -1;

        Diligent::String title("GRACE Engine");
        switch (DevType)
        {
            case Diligent::RENDER_DEVICE_TYPE_D3D12:  title.append(" (D3D12)"); break;
            case Diligent::RENDER_DEVICE_TYPE_VULKAN: title.append(" (Vulkan)"); break;
            case Diligent::RENDER_DEVICE_TYPE_METAL:  title.append(" (Metal)"); break;
            default:
                UNEXPECTED("Unexpected device type");
        }

        if (!CreateWindow(title.c_str()))
            return -1;

        PollEvents();
        SetWindowPlatformSpecificHints(DevType);

        SCDesc.Width = static_cast<Diligent::Uint32>(windowWidth);
        SCDesc.Height = static_cast<Diligent::Uint32>(windowHeight);

        if (!m_Graphics.InitRenderDevice(DevType, NativeWindow, SCDesc))
            return -1;

        if (!Initialize())
            return -1;

        using TClock = std::chrono::steady_clock;
        auto lastUpdate = TClock::now();

        while (!ShouldClose())
        {
            PollEvents();

            const auto time = TClock::now();
            const float deltaTime = std::chrono::duration<float>(time - lastUpdate).count();
            lastUpdate = time;

            m_Input.Update();
            Update(deltaTime);
            m_SceneRenderer.Render(deltaTime);
        }

        return 0;
    }

    bool GraceApplication::Initialize() {
        try
        {
            if (!m_Camera.Initialize())
                return false;
            if(!m_SceneRenderer.InitializeRenderPipeline())
                return false;
            return true;
        }
        catch (const std::exception& e) {
            std::cerr << "Failed to initialize render pipeline: "
                      << e.what() << std::endl;
            return false;
        }
    }

    void GraceApplication::Update(float deltaTime) {

        m_Camera.Update(m_Input, deltaTime);
        float scrollInput = m_Input.GetMouseState().WheelDelta.y;
        m_Camera.OnScroll(scrollInput);
        m_Camera.UpdateZoom(deltaTime);
        m_Input.ClearState();
        const Diligent::SwapChainDesc& swapChainDesc = m_Graphics.GetSwapChain()->GetDesc();

        float aspectRatio = static_cast<float>(swapChainDesc.Width) / static_cast<float>(swapChainDesc.Height);

        m_Camera.SetProjAttribs(
                0.1f,
                100.0f,
                aspectRatio,
                glm::radians(45.0f),
                m_Graphics.GetSwapChain()->GetDesc().PreTransform);

        m_SceneRenderer.SetProjMatrix(m_Camera.GetProjMatrix());
        m_SceneRenderer.SetViewMatrix(m_Camera.GetViewMatrix());
    }

    void GraceApplication::KeyEvent(Input::Key key, Input::KeyState state) {
        m_Input.OnKeyEvent(key, state);
    }

    void GraceApplication::MouseEvent(glm::vec2 pos) {
        m_Input.OnMouseEvent(pos);
    }

    void GraceApplication::MouseScroll(glm::vec2 pos) {
        m_Input.SetScrolWheelState(pos);
    }

    void GraceApplication::FramebufferResized(int width, int height) {
        if (m_Graphics.GetSwapChain() != nullptr)
            m_Graphics.OnResize(width, height);
    }

} // GRACE

int main(int argc, const char** argv)
{
    GRACE::GraceApplication application;
    return application.Run(argc, argv);
}