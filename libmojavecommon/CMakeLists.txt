add_library(mojavecommon${QT_MAJOR_VERSION} OBJECT mojaveboxshadowrenderer.cpp)

set_target_properties(mojavecommon${QT_MAJOR_VERSION} PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

target_link_libraries(mojavecommon${QT_MAJOR_VERSION}
    PUBLIC
        Qt${QT_MAJOR_VERSION}::Core
        Qt${QT_MAJOR_VERSION}::Gui)
