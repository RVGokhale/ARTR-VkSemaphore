cls

del VK.exe

del VK.obj

del VK.res

cl.exe /c /EHsc /I C:\VulkanSDK\vulkan\Include VK.cpp

rc.exe VK.rc

link.exe VK.obj VK.res /LIBPATH:C:\VulkanSDK\vulkan\lib user32.lib gdi32.lib /SUBSYSTEM:WINDOWS


