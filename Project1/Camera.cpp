#include "Camera.h"
#include "imgui/imgui.h"
#include "ChiliMath.h"
#include "Graphics.h"
#include <algorithm>
#include <cmath>

namespace dx = DirectX;

Camera::Camera(Graphics& gfx, std::string name, DirectX::XMFLOAT3 homePos, float homePitch, float homeYaw, bool tethered) noexcept
	:
	name(std::move(name)),
	homePos(homePos),
	homePitch(homePitch),
	homeYaw(homeYaw),
	proj(gfx, 1.0f, 9.0f / 16.0f, 0.5f, 400.0f),
	indicator(gfx),
	tethered(tethered)
{
	if (tethered)
	{
		pos = homePos;
		indicator.SetPos(pos);
		proj.SetPos(pos);
	}
	Reset(gfx);
}

void Camera::BindToGraphics(Graphics& gfx) const
{
	gfx.SetCamera(GetMatrix());
	gfx.SetProjection(proj.GetMatrix());
}

DirectX::XMMATRIX Camera::GetMatrix() const noexcept
{
	//防止镜头不是面向模型时上下移动出现问题
	using namespace dx;

	const auto lookVector = GetForward();
	// generate camera transform (applied to all objects to arrange them relative
	// to camera position/orientation in world) from cam position and direction
	// camera "top" always faces towards +Y (cannot do a barrel roll)
	const auto camPosition = XMLoadFloat3(&pos);
	const auto camTarget = camPosition + lookVector;
	return XMMatrixLookAtLH(camPosition, camTarget, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));//指定了摄像机向上的方向
}

DirectX::XMMATRIX Camera::GetProjection() const noexcept
{
	return proj.GetMatrix();
}

void Camera::SpawnControlWidgets(Graphics& gfx) noexcept
{
	bool rotDirty = false;
	bool posDirty = false;
	const auto dcheck = [](bool d, bool& carry) { carry = carry || d; };
	if (!tethered)
	{
		ImGui::Text("Position");
		dcheck(ImGui::SliderFloat("X", &pos.x, -80.0f, 80.0f, "%.1f"), posDirty);
		dcheck(ImGui::SliderFloat("Y", &pos.y, -80.0f, 80.0f, "%.1f"), posDirty);
		dcheck(ImGui::SliderFloat("Z", &pos.z, -80.0f, 80.0f, "%.1f"), posDirty);
	}
	ImGui::Text("Orientation");
	dcheck(ImGui::SliderAngle("Pitch", &pitch, 0.995f * -90.0f, 0.995f * 90.0f), rotDirty);
	dcheck(ImGui::SliderAngle("Yaw", &yaw, -180.0f, 180.0f), rotDirty);
	proj.RenderWidgets(gfx);
	ImGui::Checkbox("Camera Indicator", &enableCameraIndicator);
	ImGui::Checkbox("Frustum Indicator", &enableFrustumIndicator);
	ImGui::SliderFloat("Speed", &speedFactor, 0.5f, 3.0f, "%.1f");
	if (ImGui::Button("Reset"))
	{
		Reset(gfx);
	}

	if (rotDirty)
	{
		const dx::XMFLOAT3 angles = { pitch,yaw,0.0f };
		indicator.SetRotation(angles);
		proj.SetRotation(angles);
	}
	if (posDirty)
	{
		indicator.SetPos(pos);
		proj.SetPos(pos);
	}
}

void Camera::Reset(Graphics& gfx) noexcept
{
	if (!tethered)
	{
		pos = homePos;
		indicator.SetPos(pos);
		proj.SetPos(pos);
	}
	pitch = homePitch;
	yaw = homeYaw;

	const dx::XMFLOAT3 angles = { pitch,yaw,0.0f };
	indicator.SetRotation(angles);
	proj.SetRotation(angles);
	proj.Reset(gfx);
}


void Camera::Rotate(float dx, float dy) noexcept
{
	yaw = wrap_angle(yaw + dx * rotationSpeed);
	pitch = std::clamp(pitch + dy * rotationSpeed, 0.995f * -PI / 2.0f, 0.995f * PI / 2.0f);//限制上下旋转角度
	const dx::XMFLOAT3 angles = { pitch,yaw,0.0f };
	indicator.SetRotation(angles);
	proj.SetRotation(angles);
}

void Camera::Orbit(const DirectX::XMFLOAT3& center, float dx, float dy) noexcept
{
	if (tethered)
	{
		return;
	}
	const auto target = dx::XMLoadFloat3(&center);
	const auto eye = dx::XMLoadFloat3(&pos);
	const auto toCenter = dx::XMVectorSubtract(target, eye);
	const float radius = dx::XMVectorGetX(dx::XMVector3Length(toCenter));
	if (radius < 0.001f)
	{
		return;
	}

	dx::XMFLOAT3 offset;
	dx::XMStoreFloat3(&offset, toCenter);
	const float horizontal = std::hypot(offset.x, offset.z);
	if (horizontal > 0.001f)
	{
		yaw = std::atan2(offset.x, offset.z);
	}
	pitch = std::atan2(-offset.y, horizontal);
	Rotate(dx, dy);

	const auto forward = GetForward();
	dx::XMFLOAT3 newPos;
	dx::XMStoreFloat3(&newPos, dx::XMVectorSubtract(target , dx::XMVectorScale(forward , radius)));
	SetPos(newPos);
}
//计算临时中心
DirectX::XMFLOAT3 Camera::GetOrbitPivot(const DirectX::XMFLOAT3& sceneCenter) const noexcept
{
	const auto eye = dx::XMLoadFloat3(&pos);
	const auto center = dx::XMLoadFloat3(&sceneCenter);
	const auto offset = dx::XMVectorSubtract(center, eye);

	const float distance = dx::XMVectorGetX(dx::XMVector3Length(offset));
	const float radius = std::max(distance, 1.0f);

	dx::XMFLOAT3 pivot;
	dx::XMStoreFloat3(&pivot, dx::XMVectorAdd(
		eye, dx::XMVectorScale(GetForward(), radius)
	));
	return pivot;
}
//聚焦中心
bool Camera::FocusStep(const DirectX::XMFLOAT3& target, float dt) noexcept
{
	if (tethered)
	{
		return false;
	}

	const float x = target.x - pos.x;
	const float y = target.y - pos.y;
	const float z = target.z - pos.z;
	const float horizontal = std::hypot(x, z);

	if (std::hypot(horizontal, y) < 0.001f)
	{
		return false;
	}

	const float targetYaw = horizontal > 0.001f ? std::atan2(x, z) : yaw;
	const float pitchLimit = 0.995f * PI / 2.0f;
	const float targetPitch = std::clamp(
		std::atan2(-y, horizontal), -pitchLimit, pitchLimit
	);

	const float yawError = wrap_angle(targetYaw - yaw);
	const float pitchError = targetPitch - pitch;

	const bool done = std::abs(yawError) < 0.001f &&
		std::abs(pitchError) < 0.001f;

	const float alpha = done ? 1.0f : 1.0f - std::exp(-12.0f * dt);

	yaw = wrap_angle(yaw + yawError * alpha);
	pitch += pitchError * alpha;

	const dx::XMFLOAT3 angles{ pitch, yaw, 0.0f };
	indicator.SetRotation(angles);
	proj.SetRotation(angles);

	return !done;
}

void Camera::Translate(DirectX::XMFLOAT3 translation) noexcept
{
	if (!tethered)
	{
		dx::XMStoreFloat3(&translation, dx::XMVector3Transform(
			dx::XMLoadFloat3(&translation),
			dx::XMMatrixRotationRollPitchYaw(pitch, yaw, 0.0f) *
			dx::XMMatrixScaling(travelSpeed, travelSpeed, travelSpeed)
		));
		pos = {
			pos.x + translation.x,
			pos.y + translation.y,
			pos.z + translation.z
		};
		indicator.SetPos(pos);
		proj.SetPos(pos);
	}
}

DirectX::XMFLOAT3 Camera::GetPos() const noexcept
{
	return pos;
}

void Camera::SetPos(const DirectX::XMFLOAT3& pos) noexcept
{
	this->pos = pos;
	indicator.SetPos(pos);
	proj.SetPos(pos);
}

const std::string& Camera::GetName() const noexcept
{
	return name;
}

void Camera::LinkTechniques(Rgph::RenderGraph& rg)
{
	indicator.LinkTechniques(rg);
	proj.LinkTechniques(rg);
}

void Camera::Submit(size_t channels) const
{
	if (enableCameraIndicator)
	{
		indicator.Submit(channels);
	}
	if (enableFrustumIndicator)
	{
		proj.Submit(channels);
	}
}

dx::XMVECTOR Camera::GetForward() const noexcept
{
	return dx::XMVector3TransformNormal(
		dx::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f),
		dx::XMMatrixRotationRollPitchYaw(pitch, yaw, 0.0f)
	);
}