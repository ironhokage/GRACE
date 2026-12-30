#include "Camera.h"
#include "DebugUtilities.hpp"
#include "glm/common.hpp"
#include "glm/ext.hpp"
#include "glm/ext/quaternion_geometric.hpp"
#include "glm/geometric.hpp"
#include "glm/trigonometric.hpp"

namespace GRACE 
{
    #pragma region Normal Camera

    // Lifecycle
    Camera::~Camera() {}

    bool Camera::Initialize() { 
    try
        {
            SetPos(glm::vec3(4.0f, 3.0f, 4.0f));

            SetRotationSpeed(0.005f);
            SetMoveSpeed(3.15f);

            return true;
        }
        catch(const std::exception& e){
            std::cerr << "Failed to initialize camera: "
                      << e.what() << std::endl;
            return false;
        }
    }

    // Per-frame camera update
    void Camera::Update(Input &inputController, float ElapsedTime) 
    {
        // Forward/Backward Camera Movement
        int sagitalAxis = inputController.IsKeyDown(Input::Key::KB_Forward) - 
        inputController.IsKeyDown(Input::Key::KB_Backward);
        
        // Right/Left Camera Movement
        int transversalAxis = inputController.IsKeyDown(Input::Key::KB_Right) - 
        inputController.IsKeyDown(Input::Key::KB_Left);
        
        // Up/Down Camera Movement
        int polarAxis = inputController.IsKeyDown(Input::Key::KB_Down) -
        inputController.IsKeyDown(Input::Key::KB_Up);

        DesiredAxis = {transversalAxis, polarAxis, sagitalAxis};
        if(glm::length(DesiredAxis) != 0.0f)
            DesiredAxis = glm::normalize(DesiredAxis);

        CalculateSmoothMovement(ElapsedTime, CamMoveDir, DesiredAxis);

        CamMoveDir = glm::clamp(CamMoveDir, -25.0f, 25.0f);

        m_fCurrentSpeed = length(CamMoveDir) * m_fMoveSpeed;

        glm::vec3 posDelta = CamMoveDir * ElapsedTime;

        {
            const auto &mouseState = inputController.GetMouseState();
            float MouseDeltaX = 0;
            float MouseDeltaY = 0;

            float check = inputController.IsKeyDown(Input::Key::MB_Right) || inputController.IsKeyDown(Input::Key::MB_Left);

            if (m_LastMouseState.PosX >= 0 && m_LastMouseState.PosY >= 0) 
            {
                MouseDeltaX = (mouseState.PosX - m_LastMouseState.PosX) * check;
                MouseDeltaY = (mouseState.PosY - m_LastMouseState.PosY) * check;
            }

            m_LastMouseState = mouseState;

            const float zoomSensitivity = sensitivityScale();
            float fYawDelta = MouseDeltaX * m_fRotationSpeed * zoomSensitivity;
            float fPitchDelta = MouseDeltaY * m_fRotationSpeed * zoomSensitivity;

            float inverseT = (glm::abs(m_lookAt_Pitch) - glm::radians(m_fPitchUpperLimitStart))/
                                (glm::half_pi<glm::float32>() - glm::radians(m_fPitchUpperLimitStart));

            inverseT = glm::clamp(inverseT, 0.0f, 1.0f);
            float towardLimit = (glm::sign(m_lookAt_Pitch) * glm::sign(fPitchDelta)) > 0.0f;
            inverseT = 1 - inverseT * towardLimit * m_fHandness;

            m_lookAt_Yaw += fYawDelta * m_fHandness * check;
            m_lookAt_Pitch += fPitchDelta * check * inverseT;

            m_lookAt_Pitch = glm::clamp(m_lookAt_Pitch, -glm::half_pi<glm::float32>(),
                                        +glm::half_pi<glm::float32>());
                
            CalculateSmoothRotation(ElapsedTime, m_fYawAngle,  m_lookAt_Yaw);
            CalculateSmoothRotation(ElapsedTime, m_fPitchAngle,  m_lookAt_Pitch);
        }

        glm::mat4 ReferenceRotation = GetReferenceRotiation();

        glm::mat4 CamRot =
            glm::rotate(glm::mat4{1.0f}, m_fYawAngle, m_ReferenceUpAxis) *
            glm::rotate(glm::mat4{1.0f}, m_fPitchAngle, m_ReferenceRightAxis) *
            ReferenceRotation;

        // Convert camera-local movement to world space.
        m_Pos += glm::mat3(CamRot) * posDelta * m_fMoveSpeed;

        glm::mat4 WorldRotation = glm::transpose(CamRot);

        // Build the view matrix: inverse rotation, then inverse translation.
        m_ViewMatrix = WorldRotation * glm::translate(glm::mat4{1.0f}, -m_Pos);

        m_WorldMatrix = glm::translate(glm::mat4{1.0f}, m_Pos) * CamRot;
    }

    // Reference coordinate system
    glm::mat4 Camera::GetReferenceRotiation() const
    {
        return glm::mat4
        {
            m_ReferenceRightAxis.x, m_ReferenceRightAxis.y, m_ReferenceRightAxis.z, 0,
            m_ReferenceUpAxis.x, m_ReferenceUpAxis.y, m_ReferenceUpAxis.z, 0,
            m_ReferenceAheadAxis.x, m_ReferenceAheadAxis.y, m_ReferenceAheadAxis.z, 0,
            0, 0, 0, 1
        };
    }

    void Camera::SetReferenceAxes(const glm::vec3 &ReferenceRightAxis, const glm::vec3 &ReferenceUpAxis, bool IsRightHanded)
    {
        constexpr float Epsilon = 1e-5f;
        if (length(ReferenceRightAxis) < Epsilon)
        {
            LOG_WARNING_MESSAGE("Reference right axis must be non-zero; keeping the previous camera axes.");
            return;
        }

        const glm::vec3 normalizedRight = normalize(ReferenceRightAxis);
        const glm::vec3 orthogonalUp = ReferenceUpAxis - dot(ReferenceUpAxis, normalizedRight) * normalizedRight;
        if (length(orthogonalUp) < Epsilon)
        {
            LOG_WARNING_MESSAGE("Reference right and up axes must not be collinear; keeping the previous camera axes.");
            return;
        }

        m_ReferenceRightAxis = normalizedRight;
        m_ReferenceUpAxis = ReferenceUpAxis - dot(ReferenceUpAxis, m_ReferenceRightAxis) * m_ReferenceRightAxis;

        auto UpLength = length(m_ReferenceUpAxis);
        m_ReferenceUpAxis /= UpLength;

        m_fHandness = IsRightHanded ? 1.0f : -1.0f;
        m_ReferenceAheadAxis = m_fHandness * cross(m_ReferenceRightAxis, m_ReferenceUpAxis);
        auto AheadLen        = length(m_ReferenceAheadAxis);

        if (AheadLen < Epsilon)
        {
            AheadLen = Epsilon;
            LOG_WARNING_MESSAGE("Ahead axis is not well defined");
        }
        m_ReferenceAheadAxis /= AheadLen;

    }

    // Camera orientation
    void Camera::SetRotation(float Yaw, float Pitch) {
        m_fYawAngle = m_lookAt_Yaw = Yaw;
        m_fPitchAngle = m_lookAt_Pitch = glm::clamp(Pitch, -glm::half_pi<glm::float32>(), +glm::half_pi<glm::float32>());
    }

    // Projection
    void Camera::SetProjAttribs(glm::float32 NearClipPlane, 
        glm::float32 FarClipPlane, 
        glm::float32 AspectRatio, 
        glm::float32 FOV, 
        Diligent::SURFACE_TRANSFORM SrfPreTransform)
    {
        if (NearClipPlane <= 0.0f || FarClipPlane <= NearClipPlane || AspectRatio <= 0.0f || FOV <= 0.0f || FOV >= glm::pi<glm::float32>()) {
            LOG_WARNING_MESSAGE("Invalid camera projection parameters; keeping the previous projection.");
            return;
        }
        m_ProjAttribs.NearClipPlane = NearClipPlane;
        m_ProjAttribs.FarClipPlane = FarClipPlane;
        m_ProjAttribs.AspectRatio = AspectRatio;
        m_ProjAttribs.FOV = glm::degrees(FOV);
<<<<<<< HEAD

        m_ProjAttribs.PreTransform  = SrfPreTransform;

       m_ProjMatrix = glm::perspectiveLH_ZO(
        glm::radians(fov()), AspectRatio, NearClipPlane, FarClipPlane);
=======
        m_ProjAttribs.PreTransform = SrfPreTransform;
        m_ProjMatrix = glm::perspectiveLH_ZO(glm::radians(fov()), AspectRatio, NearClipPlane, FarClipPlane);

>>>>>>> aed849c09302ecc49aecf4dcab083f7fb64a4103
    }

    // Smoothing helpers
    void Camera::CalculateSmoothMovement(float deltaTime, glm::vec3& currentAxis, glm::vec3 desiredAxis) const 
    {
        float lerp = 1.0f - glm::exp(-m_fResponsiveness * deltaTime);
        // To lerp two float values, we use this formula of b - a, b being the bigger value and a the smaller one, 
        // then use use lerp so we arrive at b in a more controller manner
        currentAxis = glm::mix(currentAxis, desiredAxis, lerp);
    }
    void Camera::CalculateSmoothRotation(float deltaTime, float& currentAngle, float desiredAngle) const {
        float lerp = 1.0f - glm::exp(-m_fResponsiveness * deltaTime);
        float distance = (desiredAngle - currentAngle) * lerp;
        currentAngle += distance;
    }

    #pragma endregion

    #pragma region Camera Zoom

    // Zoom
    void Camera::Reset()
    {
        m_target = 0.0f;
    }

    void Camera::UpdateZoom(float ElapsedTime) {
        if (ElapsedTime <= 0.0f) return;

        // Exact critically damped spring: same motion at any frame rate.
        const float omega = 2.0f / glm::max(m_ProjAttribs.smoothTime, 0.0001f);
        const float change = m_zoom - m_target;
        const float temp = (m_velocity + omega * change) * ElapsedTime;
        const float decay = glm::exp(-omega * ElapsedTime);

        m_velocity = (m_velocity - omega * temp) * decay;
        m_zoom = m_target + (change + temp) * decay;

        // Settle once the remaining motion is invisible.
        if (glm::abs(m_zoom - m_target) < 0.0001f && glm::abs(m_velocity) < 0.001f)
        {
            m_zoom = m_target;
            m_velocity = 0.0f;
        }
    }
    float Camera::fov() const { 
        const float tangent = halfTan(m_ProjAttribs.FOV) * glm::exp(-m_zoom);
    return glm::degrees(2.0f * glm::atan(tangent)); 
    }

    float Camera::zoomForFov(float fovDegrees) const {  
        return glm::log(halfTan(m_ProjAttribs.FOV) / halfTan(fovDegrees)); 
    }

    float Camera::sensitivityScale() const { 
        return glm::clamp(glm::exp(-m_zoom), m_ProjAttribs.minSensitivity, 1.0f); 
    }

    void Camera::OnScroll(float scrollY) {
        if (glm::abs(scrollY) <= m_ProjAttribs.scrollDeadzone) return;

        m_target = glm::clamp(
            m_target + scrollY * m_ProjAttribs.zoomPerStep,
            0.0f,
            zoomForFov(m_ProjAttribs.zoomInLimitFOV));
    }

    #pragma endregion
}