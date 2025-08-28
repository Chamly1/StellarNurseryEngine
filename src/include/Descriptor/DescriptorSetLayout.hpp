#ifndef DESCRIPTORSETLAYOUT_HPP
#define DESCRIPTORSETLAYOUT_HPP

#include "Device.hpp"

#include <memory>
#include <unordered_map>

class DescriptorSetLayout {
private:
	Device& mDevice;
	VkDescriptorSetLayout mDescriptorSetLayout;
	std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> mBindings;

public:
	class Builder {
	private:
		Device& mDevice;
		std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> mBindings{};

	public:
		Builder(Device& device) : mDevice{ device } {}

		Builder& addBinding(
			uint32_t binding,
			VkDescriptorType descriptorType,
			VkShaderStageFlags stageFlags,
			uint32_t count = 1);
		std::unique_ptr<DescriptorSetLayout> build() const;
	};

	DescriptorSetLayout(Device& device, std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> bindings);
	~DescriptorSetLayout();

	VkDescriptorSetLayout getDescriptorSetLayout() const { return mDescriptorSetLayout; }

	DescriptorSetLayout(const DescriptorSetLayout& other) = delete;
	DescriptorSetLayout& operator=(const DescriptorSetLayout& other) = delete;
	DescriptorSetLayout(DescriptorSetLayout&& other) = delete;
	DescriptorSetLayout& operator=(DescriptorSetLayout&& other) = delete;

	friend class DescriptorWriter;
};

#endif // DESCRIPTORSETLAYOUT_HPP
