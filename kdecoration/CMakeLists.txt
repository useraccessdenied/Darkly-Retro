add_definitions(-DTRANSLATION_DOMAIN="aero_kwin_deco")

################# configuration #################
configure_file(config-aero.h.cmake ${CMAKE_CURRENT_BINARY_DIR}/config-aero.h )

################# includes #################
include_directories(${CMAKE_SOURCE_DIR}/libaerocommon)
include_directories(${CMAKE_BINARY_DIR}/libaerocommon)

################# newt target #################
### plugin classes
set(aerodecoration_SRCS
    aerobutton.cpp
    aerodecoration.cpp
    aeroexceptionlist.cpp
    aerosettingsprovider.cpp
)
### build library
kconfig_add_kcfg_files(aerodecoration_SRCS aerosettings.kcfgc)
add_library(aerodecoration MODULE
    ${aerodecoration_SRCS}
    ${aerodecoration_config_SRCS}
    ${aerodecoration_config_PART_FORMS_HEADERS})

set_target_properties(aerodecoration PROPERTIES
    OUTPUT_NAME org.kde.aero
)

target_link_libraries(aerodecoration
     PRIVATE
        aerocommon6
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
install(TARGETS aerodecoration DESTINATION ${KDE_INSTALL_PLUGINDIR}/${KDECORATION_PLUGIN_DIR})
install(FILES config/aerodecorationconfig.desktop DESTINATION  ${KDE_INSTALL_DATADIR}/kservices6)
add_subdirectory(config)
