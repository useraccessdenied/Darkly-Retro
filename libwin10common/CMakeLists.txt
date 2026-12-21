add_library(win10common${QT_MAJOR_VERSION} OBJECT win10boxshadowrenderer.cpp)

set_target_properties(win10common${QT_MAJOR_VERSION} PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

target_link_libraries(win10common${QT_MAJOR_VERSION}
    PUBLIC
        Qt${QT_MAJOR_VERSION}::Core
        Qt${QT_MAJOR_VERSION}::Gui)
