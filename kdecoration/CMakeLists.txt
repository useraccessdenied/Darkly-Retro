add_definitions(-DTRANSLATION_DOMAIN="mojave_kwin_deco")

################# configuration #################
configure_file(config-mojave.h.cmake ${CMAKE_CURRENT_BINARY_DIR}/config-mojave.h )

################# includes #################
include_directories(${CMAKE_SOURCE_DIR}/libmojavecommon)
include_directories(${CMAKE_BINARY_DIR}/libmojavecommon)

################# newt target #################
### plugin classes
set(mojavedecoration_SRCS
    mojavebutton.cpp
    mojavedecoration.cpp
    mojaveexceptionlist.cpp
    mojavesettingsprovider.cpp
)
### build library
kconfig_add_kcfg_files(mojavedecoration_SRCS mojavesettings.kcfgc)
add_library(mojavedecoration MODULE
    ${mojavedecoration_SRCS}
    ${mojavedecoration_config_SRCS}
    ${mojavedecoration_config_PART_FORMS_HEADERS})

set_target_properties(mojavedecoration PROPERTIES
    OUTPUT_NAME org.kde.mojave
)

target_link_libraries(mojavedecoration
     PRIVATE
        mojavecommon6
        KF6::CoreAddons
        KF6::ConfigWidgets
        KF6::GuiAddons
        KF6::I18n
        KF6::IconThemes
        KF6::WindowSystem
        KF6::KCMUtils
        Qt6::DBus
        KDecoration3::KDecoration
)
install(TARGETS mojavedecoration DESTINATION ${KDE_INSTALL_PLUGINDIR}/${KDECORATION_PLUGIN_DIR})
install(FILES config/mojavedecorationconfig.desktop DESTINATION  ${KDE_INSTALL_DATADIR}/kservices6)
add_subdirectory(config)
