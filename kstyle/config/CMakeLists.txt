### configuration plugin
add_definitions(-DTRANSLATION_DOMAIN=\"win10_style_config\")
set(kstyle_win10_config_PART_SRCS win10styleconfig.cpp)

set(kstyle_win10_config_PART_SRCS ${kstyle_win10_config_PART_SRCS} win10styleconfigmodule.cpp)

kconfig_add_kcfg_files(kstyle_win10_config_PART_SRCS ../win10styleconfigdata.kcfgc)
set(kstyle_win10_config_PART_FORMS ui/win10styleconfig.ui)
ki18n_wrap_ui(kstyle_win10_config_PART_FORMS_HEADERS ${kstyle_win10_config_PART_FORMS})

kcoreaddons_add_plugin(win10styleconfig SOURCES
    ${kstyle_win10_config_PART_SRCS}
    ${kstyle_win10_config_PART_FORMS_HEADERS}
    INSTALL_NAMESPACE "kstyle_config"
)

target_link_libraries(win10styleconfig Qt6::Core Qt6::Gui Qt6::Widgets Qt6::DBus)
target_link_libraries(win10styleconfig KF6::CoreAddons KF6::ConfigCore KF6::ConfigWidgets KF6::I18n)
if(QT_MAJOR_VERSION STREQUAL "6")
    target_link_libraries(win10styleconfig KF6::KCMUtils)
endif()
kcmutils_generate_desktop_file(win10styleconfig)

set(win10_settings_SOURCES main.cpp)
add_executable(win10-settings ${win10_settings_SOURCES} )
target_link_libraries(win10-settings Qt6::Core Qt6::Gui Qt6::Widgets )
target_link_libraries(win10-settings KF6::I18n KF6::KCMUtils KF6::CoreAddons)

set_target_properties(win10-settings PROPERTIES OUTPUT_NAME win10-settings${QT_MAJOR_VERSION})

install(TARGETS win10-settings ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})

# icon
ecm_install_icons(ICONS sc-apps-win10-settings.svgz
    DESTINATION ${KDE_INSTALL_ICONDIR}
    THEME hicolor )


