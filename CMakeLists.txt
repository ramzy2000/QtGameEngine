cmake_minimum_required(VERSION 3.19)
include(FetchContent)
project(QtGameEngine LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets OpenGLWidgets)

# get external libs
FetchContent_Declare(
    entt
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG        v4.0.0 # release-1.10.0
)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
)

FetchContent_MakeAvailable(entt glm)

qt_standard_project_setup()

qt_add_executable(QtGameEngine
    WIN32 MACOSX_BUNDLE
    main.cpp
    MainWindow.cpp
    MainWindow.h
    MainWindow.ui
    GameWindow.h GameWindow.cpp
    EntityManager.h EntityManager.cpp
    scene/Scene.h
    scene/TestScene.h scene/TestScene.cpp
    SceneManager.h SceneManager.cpp
    Logger.h Logger.cpp
    LoggerWidget.h LoggerWidget.cpp
    component/Position.h
    Engine.h Engine.cpp
    system/System.h system/System.cpp
    AssetManager.h AssetManager.cpp
    component/ShaderProgram.h
    component/Sprite.h
    entity/EntitySpawner.h entity/EntitySpawner.cpp
    entity/PlayerSpawner.h entity/PlayerSpawner.cpp
    component/tag/PlayerTag.h
    SpriteRenderer.h SpriteRenderer.cpp
    component/Size.h
    component/Rotation.h
    component/Color.h
    component/Transform.h
    entity/SpawnSprite.h entity/SpawnSprite.cpp
)

set_target_properties(QtGameEngine PROPERTIES AUTORCC ON)

target_sources(QtGameEngine
    PRIVATE
        resource.qrc
)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(QtGameEngine
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::OpenGLWidgets
        EnTT::EnTT
        glm::glm
)

install(TARGETS QtGameEngine
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET QtGameEngine
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
