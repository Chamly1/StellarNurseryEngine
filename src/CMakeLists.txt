include_directories(include)

add_library(main_obj OBJECT
"cpp/main.cpp" "cpp/App.cpp" "cpp/VulkanUtils.cpp" "cpp/utils.cpp" "cpp/Window.cpp" "cpp/Pipeline.cpp" "cpp/Device.cpp" "cpp/SwapChain.cpp" "cpp/Application.cpp" "cpp/Model.cpp" "cpp/SceneObject2D.cpp" "cpp/Renderer.cpp" "cpp/PipelineManager2D.cpp" "cpp/Camera2D.cpp" "cpp/Buffer.cpp" "cpp/Descriptor/DescriptorSetLayout.cpp" "cpp/Descriptor/DescriptorPool.cpp" "cpp/Descriptor/DescriptorWriter.cpp")