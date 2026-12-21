### configuration plugin
add_definitions(-DTRANSLATION_DOMAIN=\"mojave_style_config\")
set(kstyle_mojave_config_PART_SRCS mojavestyleconfig.cpp)

set(kstyle_mojave_config_PART_SRCS ${kstyle_mojave_config_PART_SRCS} mojavestyleconfigmodule.cpp)

kconfig_add_kcfg_files(kstyle_mojave_config_PART_SRCS ../mojavestyleconfigdata.kcfgc)
set(kstyle_mojave_config_PART_FORMS ui/mojavestyleconfig.ui)
ki18n_wrap_ui(kstyle_mojave_config_PART_FORMS_HEADERS ${kstyle_mojave_config_PART_FORMS})

kcoreaddons_add_plugin(mojavestyleconfig SOURCES
    ${kstyle_mojave_config_PART_SRCS}
    ${kstyle_mojave_config_PART_FORMS_HEADERS}
    INSTALL_NAMESPACE "kstyle_config"
)

target_link_libraries(mojavestyleconfig Qt6::Core Qt6::Gui Qt6::Widgets Qt6::DBus)
target_link_libraries(mojavestyleconfig KF6::CoreAddons KF6::ConfigCore KF6::ConfigWidgets KF6::I18n)
if(QT_MAJOR_VERSION STREQUAL "6")
    target_link_libraries(mojavestyleconfig KF6::KCMUtils)
endif()
kcmutils_generate_desktop_file(mojavestyleconfig)

set(mojave_settings_SOURCES main.cpp)
add_executable(mojave-settings ${mojave_settings_SOURCES} )
target_link_libraries(mojave-settings Qt6::Core Qt6::Gui Qt6::Widgets )
target_link_libraries(mojave-settings KF6::I18n KF6::KCMUtils KF6::CoreAddons)

set_target_properties(mojave-settings PROPERTIES OUTPUT_NAME mojave-settings${QT_MAJOR_VERSION})

install(TARGETS mojave-settings ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})

# icon
ecm_install_icons(ICONS sc-apps-mojave-settings.svgz
    DESTINATION ${KDE_INSTALL_ICONDIR}
    THEME hicolor )


