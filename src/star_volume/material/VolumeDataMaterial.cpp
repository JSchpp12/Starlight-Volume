#include "star_volume/material/VolumeDataMaterial.hpp"

#include <cassert>
#include <utility>

namespace star::volume
{

VolumeDataMaterial::VolumeDataMaterial(Resources resources) : m_resources(std::move(resources))
{
    assert(m_resources.randomTexture.isInitialized() && "VolumeDataMaterial requires a random texture");
    assert(m_resources.vdbBuffer.isInitialized() && "VolumeDataMaterial requires a VDB buffer");
    assert(m_resources.cameraExtraBuffer.isInitialized() && "VolumeDataMaterial requires a camera extra buffer");
    assert(m_resources.transmittanceNoiseTexture.isInitialized() &&
           "VolumeDataMaterial requires a transmittance noise texture");
}

void VolumeDataMaterial::addGlobalSetLayoutTo(star::StarDescriptorSetLayout::Builder &builder)
{
    builder.addBinding(0, vk::DescriptorType::eUniformBuffer, vk::ShaderStageFlagBits::eCompute)
        .addBinding(1, vk::DescriptorType::eUniformBuffer, vk::ShaderStageFlagBits::eCompute)
        .addBinding(2, vk::DescriptorType::eStorageBuffer, vk::ShaderStageFlagBits::eCompute)
        .addBinding(3, vk::DescriptorType::eUniformBuffer, vk::ShaderStageFlagBits::eCompute)
        .addBinding(4, vk::DescriptorType::eUniformBuffer, vk::ShaderStageFlagBits::eCompute)
        .addBinding(5, vk::DescriptorType::eUniformBuffer, vk::ShaderStageFlagBits::eCompute)
        .addBinding(6, vk::DescriptorType::eUniformBuffer, vk::ShaderStageFlagBits::eCompute);
}

void VolumeDataMaterial::addVolumeSetLayoutTo(star::StarDescriptorSetLayout::Builder &builder)
{
    builder.addBinding(0, vk::DescriptorType::eStorageImage, vk::ShaderStageFlagBits::eCompute)
        .addBinding(1, vk::DescriptorType::eStorageBuffer, vk::ShaderStageFlagBits::eCompute)
        .addBinding(2, vk::DescriptorType::eUniformBuffer, vk::ShaderStageFlagBits::eCompute)
        .addBinding(3, vk::DescriptorType::eStorageBuffer, vk::ShaderStageFlagBits::eCompute)
        .addBinding(4, vk::DescriptorType::eStorageImage, vk::ShaderStageFlagBits::eCompute);
}

std::vector<std::pair<vk::DescriptorType, const int>> VolumeDataMaterial::getDescriptorRequests(
    int numFramesInFlight) const
{
    return {
        {vk::DescriptorType::eStorageImage, 2 * numFramesInFlight},
        {vk::DescriptorType::eStorageBuffer, 3 * numFramesInFlight},
        {vk::DescriptorType::eUniformBuffer, 7 * numFramesInFlight},
    };
}

void VolumeDataMaterial::addDescriptorSetLayoutsTo(star::StarDescriptorSetLayout::Builder &builder) const
{
    addVolumeSetLayoutTo(builder);
}

std::unique_ptr<star::StarShaderInfo> VolumeDataMaterial::buildShaderInfo(star::core::device::DeviceContext &context,
                                                                          uint8_t numFramesInFlight,
                                                                          star::StarShaderInfo::Builder builder)
{
    auto assertPerFrameHandles = [](const std::vector<star::Handle> &handles, uint8_t numFramesInFlight) {
        assert(handles.size() >= static_cast<size_t>(numFramesInFlight) &&
               "VolumeDataMaterial requires one handle per frame in flight");
        for (uint8_t i = 0; i < numFramesInFlight; i++)
        {
            assert(handles.at(i).isInitialized() &&
                   "VolumeDataMaterial requires an initialized handle for every frame in flight");
        }
    };

    assertPerFrameHandles(m_resources.globals.camera, numFramesInFlight);
    assertPerFrameHandles(m_resources.globals.lightInfo, numFramesInFlight);
    assertPerFrameHandles(m_resources.globals.lightList, numFramesInFlight);
    assertPerFrameHandles(m_resources.globals.instanceModel, numFramesInFlight);
    assertPerFrameHandles(m_resources.globals.instanceNormal, numFramesInFlight);
    assertPerFrameHandles(m_resources.globals.fog, numFramesInFlight);
    assertPerFrameHandles(m_resources.globals.shadowLightProjections, numFramesInFlight);
    assertPerFrameHandles(m_resources.activeRayStorage, numFramesInFlight);

    for (uint8_t i = 0; i < numFramesInFlight; i++)
    {
        builder.startOnFrameIndex(i);

        // Local set 0: global scene state (pipeline set 0).
        builder.startSet();
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.globals.camera.at(i)});
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.globals.lightInfo.at(i)});
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.globals.lightList.at(i)});
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.globals.instanceModel.at(i)});
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.globals.instanceNormal.at(i)});
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.globals.fog.at(i)});
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.globals.shadowLightProjections.at(i)});

        // Local set 1: volume inputs (pipeline set 1).
        builder.startSet();
        builder.add(star::StarShaderInfo::TextureInfo{m_resources.randomTexture, m_resources.randomTextureLayout,
                                                      m_resources.randomTextureViewFormat});
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.vdbBuffer});
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.cameraExtraBuffer});
        builder.add(star::StarShaderInfo::BufferInfo{m_resources.activeRayStorage.at(i)});
        builder.add(star::StarShaderInfo::TextureInfo{m_resources.transmittanceNoiseTexture,
                                                      m_resources.transmittanceNoiseLayout,
                                                      m_resources.transmittanceNoiseViewFormat});
    }

    return builder.build();
}
} // namespace star::volume
