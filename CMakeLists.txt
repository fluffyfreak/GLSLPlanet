cmake_minimum_required(VERSION 3.16.0 FATAL_ERROR)

set(CMAKE_SYSTEM_VERSION 10.0 CACHE STRING "" FORCE)

project(sphere C CXX)

option(USE_SYSTEM_LIBGLEW "Use the system's libglew" ON)

################################################################################
# Set target arch type if empty. Visual studio solution generator provides it.
################################################################################
if(NOT CMAKE_VS_PLATFORM_NAME)
    set(CMAKE_VS_PLATFORM_NAME "x64")
endif()
message("${CMAKE_VS_PLATFORM_NAME} architecture in use")

if(NOT ("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32"
     OR "${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64"))
    message(FATAL_ERROR "${CMAKE_VS_PLATFORM_NAME} arch is not supported!")
endif()

################################################################################
# Global configuration types
################################################################################
set(CMAKE_CONFIGURATION_TYPES
    "Debug"
    "PreRelease"
    "Release"
    CACHE STRING "" FORCE
)

################################################################################
# Global compiler options
################################################################################
if(MSVC)
    # remove default flags provided with CMake for MSVC
    set(CMAKE_C_FLAGS "")
    set(CMAKE_C_FLAGS_DEBUG "")
    set(CMAKE_C_FLAGS_PRERELEASE "")
    set(CMAKE_C_FLAGS_RELEASE "")
    set(CMAKE_CXX_FLAGS "")
    set(CMAKE_CXX_FLAGS_DEBUG "")
    set(CMAKE_CXX_FLAGS_PRERELEASE "")
    set(CMAKE_CXX_FLAGS_RELEASE "")
endif()

################################################################################
# Global linker options
################################################################################
if(MSVC)
    # remove default flags provided with CMake for MSVC
    set(CMAKE_EXE_LINKER_FLAGS "")
    set(CMAKE_MODULE_LINKER_FLAGS "")
    set(CMAKE_SHARED_LINKER_FLAGS "")
    set(CMAKE_STATIC_LINKER_FLAGS "")
    set(CMAKE_EXE_LINKER_FLAGS_DEBUG "${CMAKE_EXE_LINKER_FLAGS}")
    set(CMAKE_MODULE_LINKER_FLAGS_DEBUG "${CMAKE_MODULE_LINKER_FLAGS}")
    set(CMAKE_SHARED_LINKER_FLAGS_DEBUG "${CMAKE_SHARED_LINKER_FLAGS}")
    set(CMAKE_STATIC_LINKER_FLAGS_DEBUG "${CMAKE_STATIC_LINKER_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS_PRERELEASE "${CMAKE_EXE_LINKER_FLAGS}")
    set(CMAKE_MODULE_LINKER_FLAGS_PRERELEASE "${CMAKE_MODULE_LINKER_FLAGS}")
    set(CMAKE_SHARED_LINKER_FLAGS_PRERELEASE "${CMAKE_SHARED_LINKER_FLAGS}")
    set(CMAKE_STATIC_LINKER_FLAGS_PRERELEASE "${CMAKE_STATIC_LINKER_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS}")
    set(CMAKE_MODULE_LINKER_FLAGS_RELEASE "${CMAKE_MODULE_LINKER_FLAGS}")
    set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "${CMAKE_SHARED_LINKER_FLAGS}")
    set(CMAKE_STATIC_LINKER_FLAGS_RELEASE "${CMAKE_STATIC_LINKER_FLAGS}")
endif()

################################################################################
# Nuget packages function stub.
################################################################################
function(use_package TARGET PACKAGE VERSION)
    message(WARNING "No implementation of use_package. Create yours. "
                    "Package \"${PACKAGE}\" with version \"${VERSION}\" "
                    "for target \"${TARGET}\" is ignored!")
endfunction()

################################################################################
# Common utils
################################################################################
include(CMake/Utils.cmake)

################################################################################
# Additional Global Settings(add specific info there)
################################################################################
include(CMake/GlobalSettingsInclude.cmake OPTIONAL)

################################################################################
# Use solution folders feature
################################################################################
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

################################################################################
# Sub-projects
################################################################################

set(PROJECT_NAME sphere)

################################################################################
# Source groups
################################################################################
set(Header_Files
    "GLfbo.h"
    "GLprimitives.h"
    "GLvbo.h"
    "shader_heightmap.h"
    "shaderHelper.h"
    "TerrainContext.h"
    "TerrainMesh.h"
    "TerrainPatch.h"
    "TerrainPatchID.h"
    "textfile.h"
    "utils.h"
    "vcacheopt.h"
)
source_group("Header Files" FILES ${Header_Files})

set(Resource_Files__shaders
    "shaders/colourAndLit.frag"
    "shaders/colourAndLit.vert"
    "shaders/debugHeightmap.frag"
    "shaders/debugHeightmap.vert"
    "shaders/heightmap.frag"
    "shaders/heightmap.vert"
    "shaders/heightmap_gen.frag"
    "shaders/heightmap_gen.vert"
    "shaders/noise_feature_lib.glsl"
    "shaders/noise_lib.glsl"
    "shaders/patch.frag"
    "shaders/patch.vert"
    "shaders/red.frag"
    "shaders/red.vert"
    "shaders/test.frag"
    "shaders/test.vert"
)
source_group("Resource Files\\shaders" FILES ${Resource_Files__shaders})

set(Resource_Files__shaders__terrains
    "shaders/terrains/TerrainHeightAsteroid.glsl"
    "shaders/terrains/TerrainHeightAsteroid2.glsl"
    "shaders/terrains/TerrainHeightAsteroid3.glsl"
    "shaders/terrains/TerrainHeightAsteroid4.glsl"
    "shaders/terrains/TerrainHeightBarrenRock.glsl"
    "shaders/terrains/TerrainHeightBarrenRock2.glsl"
    "shaders/terrains/TerrainHeightBarrenRock3.glsl"
    "shaders/terrains/TerrainHeightFlat.glsl"
    "shaders/terrains/TerrainHeightHillsCraters.glsl"
    "shaders/terrains/TerrainHeightHillsCraters2.glsl"
    "shaders/terrains/TerrainHeightHillsDunes.glsl"
    "shaders/terrains/TerrainHeightHillsNormal.glsl"
    "shaders/terrains/TerrainHeightHillsRidged.glsl"
    "shaders/terrains/TerrainHeightHillsRivers.glsl"
    "shaders/terrains/TerrainHeightMapped.glsl"
    "shaders/terrains/TerrainHeightMapped2.glsl"
    "shaders/terrains/TerrainHeightMountainsCraters.glsl"
    "shaders/terrains/TerrainHeightMountainsCraters2.glsl"
    "shaders/terrains/TerrainHeightMountainsNormal.glsl"
    "shaders/terrains/TerrainHeightMountainsRidged.glsl"
    "shaders/terrains/TerrainHeightMountainsRivers.glsl"
    "shaders/terrains/TerrainHeightMountainsRiversVolcano.glsl"
    "shaders/terrains/TerrainHeightMountainsVolcano.glsl"
    "shaders/terrains/TerrainHeightRuggedDesert.glsl"
    "shaders/terrains/TerrainHeightRuggedLava.glsl"
    "shaders/terrains/TerrainHeightShaderFun.glsl"
    "shaders/terrains/TerrainHeightWaterSolid.glsl"
    "shaders/terrains/TerrainHeightWaterSolidCanyons.glsl"
    "shaders/terrains/Warping.glsl"
)
source_group("Resource Files\\shaders\\terrains" FILES ${Resource_Files__shaders__terrains})

set(Source_Files
    "GLfbo.cpp"
    "GLprimitives.cpp"
    "GLSLPlanet.cpp"
    "GLvbo.cpp"
    #"libs/glew/glew.c"
    "shader_heightmap.cpp"
    "shaderHelper.cpp"
    "TerrainContext.cpp"
    "TerrainMesh.cpp"
    "TerrainPatch.cpp"
    "TerrainPatchID.cpp"
    "textfile.cpp"
    "utils.cpp"
)
source_group("Source Files" FILES ${Source_Files})

set(imgui
    "libs/imgui/backends/imgui_impl_glfw.cpp"
    "libs/imgui/backends/imgui_impl_opengl3.cpp"
    "libs/imgui/imgui.cpp"
    "libs/imgui/imgui_demo.cpp"
    "libs/imgui/imgui_draw.cpp"
    "libs/imgui/imgui_tables.cpp"
    "libs/imgui/imgui_widgets.cpp"
)
source_group("imgui" FILES ${imgui})

set(ALL_FILES
    ${Header_Files}
    ${Resource_Files__shaders}
    ${Resource_Files__shaders__terrains}
    ${Source_Files}
    ${imgui}
)

################################################################################
# Target
################################################################################
add_executable(${PROJECT_NAME} ${ALL_FILES})

use_props(${PROJECT_NAME} "${CMAKE_CONFIGURATION_TYPES}" "${DEFAULT_CXX_PROPS}")
set(ROOT_NAMESPACE sphere)

set_target_properties(${PROJECT_NAME} PROPERTIES
    VS_GLOBAL_KEYWORD "Win32Proj"
)
################################################################################
# Target name
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        TARGET_NAME_DEBUG      "${PROJECT_NAME}D_x86"
        TARGET_NAME_PRERELEASE "${PROJECT_NAME}PR_x86"
        TARGET_NAME_RELEASE    "${PROJECT_NAME}_x86"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        TARGET_NAME_DEBUG      "${PROJECT_NAME}D_x64"
        TARGET_NAME_PRERELEASE "${PROJECT_NAME}PR_x64"
        TARGET_NAME_RELEASE    "${PROJECT_NAME}_x64"
    )
endif()
################################################################################
# Output directory
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        OUTPUT_DIRECTORY_DEBUG      "${CMAKE_SOURCE_DIR}/"
        OUTPUT_DIRECTORY_PRERELEASE "${CMAKE_SOURCE_DIR}/"
        OUTPUT_DIRECTORY_RELEASE    "${CMAKE_SOURCE_DIR}/"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        OUTPUT_DIRECTORY_DEBUG      "${CMAKE_SOURCE_DIR}/"
        OUTPUT_DIRECTORY_PRERELEASE "${CMAKE_SOURCE_DIR}/"
        OUTPUT_DIRECTORY_RELEASE    "${CMAKE_SOURCE_DIR}/"
    )
endif()
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        INTERPROCEDURAL_OPTIMIZATION_PRERELEASE "TRUE"
        INTERPROCEDURAL_OPTIMIZATION_RELEASE    "TRUE"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        INTERPROCEDURAL_OPTIMIZATION_PRERELEASE "TRUE"
        INTERPROCEDURAL_OPTIMIZATION_RELEASE    "TRUE"
    )
endif()
################################################################################
# MSVC runtime library
################################################################################
get_property(MSVC_RUNTIME_LIBRARY_DEFAULT TARGET ${PROJECT_NAME} PROPERTY MSVC_RUNTIME_LIBRARY)
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    string(CONCAT "MSVC_RUNTIME_LIBRARY_STR"
        $<$<CONFIG:Debug>:MultiThreadedDebugDLL>
        $<$<CONFIG:PreRelease>:MultiThreadedDebugDLL>
        $<$<CONFIG:Release>:MultiThreadedDLL>
        $<$<NOT:$<OR:$<CONFIG:Debug>,$<CONFIG:PreRelease>,$<CONFIG:Release>>>:${MSVC_RUNTIME_LIBRARY_DEFAULT}>
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    string(CONCAT "MSVC_RUNTIME_LIBRARY_STR"
        $<$<CONFIG:Debug>:MultiThreadedDebugDLL>
        $<$<CONFIG:PreRelease>:MultiThreadedDebugDLL>
        $<$<CONFIG:Release>:MultiThreadedDLL>
        $<$<NOT:$<OR:$<CONFIG:Debug>,$<CONFIG:PreRelease>,$<CONFIG:Release>>>:${MSVC_RUNTIME_LIBRARY_DEFAULT}>
    )
endif()
set_target_properties(${PROJECT_NAME} PROPERTIES MSVC_RUNTIME_LIBRARY ${MSVC_RUNTIME_LIBRARY_STR})

################################################################################
# Include directories
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    target_include_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/libs;"
        #"${CMAKE_CURRENT_SOURCE_DIR}/libs/glfw;"
        #"${CMAKE_CURRENT_SOURCE_DIR}/libs/glew/GL;"
        "${CMAKE_CURRENT_SOURCE_DIR}/libs/glm;"
        "${CMAKE_CURRENT_SOURCE_DIR}/libs/imgui;"
        "${CMAKE_CURRENT_SOURCE_DIR}/libs/imgui/backends"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    target_include_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/libs;"
        #"${CMAKE_CURRENT_SOURCE_DIR}/libs/glfw;"
        #"${CMAKE_CURRENT_SOURCE_DIR}/libs/glew/GL;"
        "${CMAKE_CURRENT_SOURCE_DIR}/libs/glm;"
        "${CMAKE_CURRENT_SOURCE_DIR}/libs/imgui;"
        "${CMAKE_CURRENT_SOURCE_DIR}/libs/imgui/backends"
    )
endif()

################################################################################
# Compile definitions
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        "$<$<CONFIG:Debug>:"
            "_DEBUG"
        ">"
        "$<$<CONFIG:PreRelease>:"
            "_DEBUG"
        ">"
        "$<$<CONFIG:Release>:"
            "NDEBUG"
        ">"
        "GLEW_STATIC;"
        "GLM_FORCE_RADIANS;"
        "_CRT_SECURE_NO_WARNINGS;"
        #"WIN32;"
        "_WINDOWS;"
        "UNICODE;"
        "_UNICODE"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        "$<$<CONFIG:Debug>:"
            "_DEBUG"
        ">"
        "$<$<CONFIG:PreRelease>:"
            "_DEBUG"
        ">"
        "$<$<CONFIG:Release>:"
            "NDEBUG"
        ">"
        "GLEW_STATIC;"
        "GLM_FORCE_RADIANS;"
        "_CRT_SECURE_NO_WARNINGS;"
        #"WIN32;"
        "_WINDOWS;"
        "UNICODE;"
        "_UNICODE"
    )
endif()

################################################################################
# Compile and link options
################################################################################
if(MSVC)
    if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
        target_compile_options(${PROJECT_NAME} PRIVATE
            $<$<CONFIG:Debug>:
                /Od;
                ${DEFAULT_CXX_DEBUG_INFORMATION_FORMAT}
            >
            $<$<CONFIG:PreRelease>:
                /GL;
                /Ox;
                /Ob2;
                /Oi;
                /GT;
                /Zi;
                /Ot
            >
            $<$<CONFIG:Release>:
                /O2;
                /Oi;
                /Gy;
                ${DEFAULT_CXX_DEBUG_INFORMATION_FORMAT};
                /fp:fast;
                /GS-
            >
            /arch:SSE2;
            /W3;
            /TP;
            ${DEFAULT_CXX_EXCEPTION_HANDLING};
            /Y-
        )
    elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
        target_compile_options(${PROJECT_NAME} PRIVATE
            $<$<CONFIG:Debug>:
                /Od;
                ${DEFAULT_CXX_DEBUG_INFORMATION_FORMAT}
            >
            $<$<CONFIG:PreRelease>:
                /GL;
                /Ox;
                /Ob2;
                /Oi;
                /GT;
                /Zi;
                /Ot
            >
            $<$<CONFIG:Release>:
                /O2;
                /Oi;
                /Gy;
                ${DEFAULT_CXX_DEBUG_INFORMATION_FORMAT};
                /fp:fast;
                /GS-
            >
            /arch:SSE2;
            /W3;
            /TP;
            ${DEFAULT_CXX_EXCEPTION_HANDLING};
            /Y-
        )
    endif()
    if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
        target_link_options(${PROJECT_NAME} PRIVATE
            $<$<CONFIG:Debug>:
                /INCREMENTAL
            >
            $<$<CONFIG:PreRelease>:
                /OPT:NOREF;
                /INCREMENTAL:NO
            >
            $<$<CONFIG:Release>:
                /OPT:REF;
                /OPT:ICF;
                /INCREMENTAL:NO
            >
            /DEBUG;
            /SUBSYSTEM:CONSOLE
        )
    elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
        target_link_options(${PROJECT_NAME} PRIVATE
            $<$<CONFIG:Debug>:
                /INCREMENTAL
            >
            $<$<CONFIG:PreRelease>:
                /INCREMENTAL:NO
            >
            $<$<CONFIG:Release>:
                /OPT:REF;
                /OPT:ICF;
                /INCREMENTAL:NO
            >
            /DEBUG;
            /SUBSYSTEM:CONSOLE
        )
    endif()
endif()

################################################################################
# Dependencies
################################################################################
#if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
#    set(ADDITIONAL_LIBRARY_DEPENDENCIES
#        "kernel32;"
#        "user32;"
#        "gdi32;"
#        "winspool;"
#        "shell32;"
#        "ole32;"
#        "oleaut32;"
#        "uuid;"
#        "comdlg32;"
#        "advapi32;"
#        "glu32;"
#        "opengl32;"
#        "glfw3"
#    )
#elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
#    set(ADDITIONAL_LIBRARY_DEPENDENCIES
#        "kernel32;"
#        "user32;"
#        "gdi32;"
#        "winspool;"
#        "shell32;"
#        "ole32;"
#        "oleaut32;"
#        "uuid;"
#        "comdlg32;"
#        "advapi32;"
#        "glu32;"
#        "opengl32;"
#        "glfw3"
#    )
#endif()

find_package(OpenGL REQUIRED COMPONENTS OpenGL)

add_library(GLEW::GLEW INTERFACE IMPORTED)
find_package(GLEW REQUIRED)

find_package(glfw3 3.3 REQUIRED)


list(APPEND ADDITIONAL_LIBRARY_DEPENDENCIES
    OpenGL::OpenGL
    OpenGL::GLU
    GLEW::GLEW
    ${GLEW_LIBRARIES}
    glfw
)

target_link_libraries(${PROJECT_NAME} PRIVATE "${ADDITIONAL_LIBRARY_DEPENDENCIES}")


