add_definitions(-DTRANSLATION_DOMAIN="win10_kwin_deco")

################# configuration #################
configure_file(config-win10.h.cmake ${CMAKE_CURRENT_BINARY_DIR}/config-win10.h )

################# includes #################
include_directories(${CMAKE_SOURCE_DIR}/libwin10common)
include_directories(${CMAKE_BINARY_DIR}/libwin10common)

################# newt target #################
### plugin classes
set(win10decoration_SRCS
    win10button.cpp
    win10decoration.cpp
    win10exceptionlist.cpp
    win10settingsprovider.cpp
)
### build library
kconfig_add_kcfg_files(win10decoration_SRCS win10settings.kcfgc)
add_library(win10decoration MODULE
    ${win10decoration_SRCS}
    ${win10decoration_config_SRCS}
    ${win10decoration_config_PART_FORMS_HEADERS})

set_target_properties(win10decoration PROPERTIES
    OUTPUT_NAME org.kde.win10
)

target_link_libraries(win10decoration
     PRIVATE
        win10common6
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
install(TARGETS win10decoration DESTINATION ${KDE_INSTALL_PLUGINDIR}/${KDECORATION_PLUGIN_DIR})
install(FILES config/win10decorationconfig.desktop DESTINATION  ${KDE_INSTALL_DATADIR}/kservices6)
add_subdirectory(config)
