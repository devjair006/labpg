workspace "PruebaLab"
    configurations { "Debug", "Release" }
    platforms { "x64" }
    startproject "Prueba1"

project "Prueba1"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++20"
    toolset "v145"
    systemversion "latest"
    
    targetdir "bin/%{cfg.buildcfg}"
    debugdir "prueba1" 
    staticruntime "off"

    -- Incluimos solo los archivos necesarios de tu carpeta prueba1
    files { 
        "prueba1/main.cpp",
        "prueba1/camera.cpp",
        "prueba1/Shader.h",
        "prueba1/Camera.h",
        "prueba1/shaderClass.cpp",
        "prueba1/shaderClass.h",
        "prueba1/Texture.cpp",
        "prueba1/Texture.h",
        "prueba1/VAO.cpp",
        "prueba1/VAO.h",
        "prueba1/VBO.cpp",
        "prueba1/VBO.h",
        "prueba1/EBO.cpp",
        "prueba1/EBO.h",
        "prueba1/camara.h"
    }

    -- Archivos de SOIL2 
    files {
        "C:/Users/jahir/OneDrive/Documentos/SOIL2/SOIL2.c",
        "C:/Users/jahir/OneDrive/Documentos/SOIL2/etc1_utils.c",
        "C:/Users/jahir/OneDrive/Documentos/SOIL2/image_DXT.c",
        "C:/Users/jahir/OneDrive/Documentos/SOIL2/image_helper.c",
        "C:/Users/jahir/OneDrive/Documentos/SOIL2/*.h"
    }

    includedirs {
        "prueba1",
        "C:/Users/jahir/OneDrive/Documentos/SOIL2",
        "C:/Users/jahir/OneDrive/Documentos/glew-2.3.1/include",
        "C:/Users/jahir/OneDrive/Documentos/glm-0.9.9.7/include",
        "C:/Users/jahir/OneDrive/Documentos/glfw/glfw-3.4.bin.WIN64/include"
    }

    libdirs {
        "C:/Users/jahir/OneDrive/Documentos/glew-2.3.1/lib/Release/x64",
        "C:/Users/jahir/OneDrive/Documentos/glfw/glfw-3.4.bin.WIN64/lib-vc2022"
    }

    links { 
        "glew32s", 
        "glfw3", 
        "opengl32", 
        "User32", 
        "Gdi32", 
        "Shell32" 
    }

    defines { "GLEW_STATIC", "_CRT_SECURE_NO_WARNINGS" }

    filter "configurations:Debug"
        defines { "DEBUG" }
        symbols "On"

    filter "configurations:Release"
        defines { "NDEBUG" }
        optimize "On"
