#pragma once

#include <starlight/virtual/StarMaterial.hpp>
#include <starlight/wrappers/graphics/StarShaderInfo.hpp>

#include <star_common/Handle.hpp>

#include <vulkan/vulkan.hpp>

#include <cstdint>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace star::volume
{
/// @brief StarMaterial owning the volume compute pipeline's global set (pipeline set 0) and volume-input set
///        (pipeline set 1).
/// @details Within this material, local set 0 is the global scene state and local set 1 is the volume-input set:
///
///          Local set 0 (pipeline set 0, globals):
///          0 = camera (uniform buffer)
///          1 = light info (uniform buffer)
///          2 = light list (storage buffer)
///          3 = instance model matrices (uniform buffer)
///          4 = instance inverse/normal matrices (uniform buffer)
///          5 = fog controller (uniform buffer)
///          6 = shadow light projections (uniform buffer)
///
///          Local set 1 (pipeline set 1, volume inputs):
///          0 = random texture (storage image)
///          1 = NanoVDB grid buffer (storage buffer)
///          2 = camera extra info (uniform buffer)
///          3 = active ray storage (storage buffer, one per frame in flight)
///          4 = transmittance precompute noise texture (storage image)
///
///          The VDB buffer at (local set 1, binding 1) is the resource targeted by SetMaterialResource when
///          switching volumes; the remaining bindings stay bound to their original resources.
class VolumeDataMaterial : public star::StarMaterial
{
  public:
    /// @brief Material-local set index of the VDB buffer binding (pipeline set 1 in the volume shaders).
    static constexpr uint32_t kVdbSetIndex = 1;
    /// @brief Binding index of the VDB buffer within the material's volume-input set.
    static constexpr uint32_t kVdbBindingIndex = 1;

    struct GlobalResources
    {
        /// @brief Per-frame-in-flight handles for the global scene-state bindings.
        std::vector<star::Handle> camera;
        std::vector<star::Handle> lightInfo;
        std::vector<star::Handle> lightList;
        std::vector<star::Handle> instanceModel;
        std::vector<star::Handle> instanceNormal;
        std::vector<star::Handle> fog;
        std::vector<star::Handle> shadowLightProjections;
    };

    struct Resources
    {
        GlobalResources globals;
        star::Handle randomTexture;
        star::Handle vdbBuffer;
        star::Handle cameraExtraBuffer;
        /// @brief Active ray storage handles, one per frame in flight.
        std::vector<star::Handle> activeRayStorage;
        star::Handle transmittanceNoiseTexture;
        vk::ImageLayout randomTextureLayout{vk::ImageLayout::eGeneral};
        vk::ImageLayout transmittanceNoiseLayout{vk::ImageLayout::eGeneral};
        std::optional<vk::Format> randomTextureViewFormat{std::nullopt};
        std::optional<vk::Format> transmittanceNoiseViewFormat{std::nullopt};
    };

    explicit VolumeDataMaterial(Resources resources);

    /// @brief Declares the global scene-state set layout (material-local set 0 / pipeline set 0).
    static void addGlobalSetLayoutTo(star::StarDescriptorSetLayout::Builder &builder);
    /// @brief Declares the volume-input set layout (material-local set 1 / pipeline set 1).
    static void addVolumeSetLayoutTo(star::StarDescriptorSetLayout::Builder &builder);

    virtual std::vector<std::pair<vk::DescriptorType, const int>> getDescriptorRequests(
        int numFramesInFlight) const override;

    /// @brief Single-set metadata entry point; adds the volume-input set layout. The phase builds both set layouts
    /// explicitly because this material owns two descriptor sets.
    virtual void addDescriptorSetLayoutsTo(star::StarDescriptorSetLayout::Builder &builder) const override;

  protected:
    virtual std::unique_ptr<star::StarShaderInfo> buildShaderInfo(core::device::DeviceContext &context,
                                                                  uint8_t numFramesInFlight,
                                                                  star::StarShaderInfo::Builder builder) override;

  private:
    Resources m_resources;
};
} // namespace star::volume
