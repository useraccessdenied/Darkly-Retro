### configuration plugin
add_definitions(-DTRANSLATION_DOMAIN=\"aero_style_config\")
set(kstyle_aero_config_PART_SRCS aerostyleconfig.cpp)

set(kstyle_aero_config_PART_SRCS ${kstyle_aero_config_PART_SRCS} aerostyleconfigmodule.cpp)

kconfig_add_kcfg_files(kstyle_aero_config_PART_SRCS ../aerostyleconfigdata.kcfgc)
set(kstyle_aero_config_PART_FORMS ui/aerostyleconfig.ui)
ki18n_wrap_ui(kstyle_aero_config_PART_FORMS_HEADERS ${kstyle_aero_config_PART_FORMS})

kcoreaddons_add_plugin(aerostyleconfig SOURCES
    ${kstyle_aero_config_PART_SRCS}
    ${kstyle_aero_config_PART_FORMS_HEADERS}
    INSTALL_NAMESPACE "kstyle_config"
)

target_link_libraries(aerostyleconfig Qt6::Core Qt6::Gui Qt6::Widgets Qt6::DBus)
target_link_libraries(aerostyleconfig KF6::CoreAddons KF6::ConfigCore KF6::ConfigWidgets KF6::I18n)
if(QT_MAJOR_VERSION STREQUAL "6")
    target_link_libraries(aerostyleconfig KF6::KCMUtils)
endif()
kcmutils_generate_desktop_file(aerostyleconfig)

set(aero_settings_SOURCES main.cpp)
add_executable(aero-settings ${aero_settings_SOURCES} )
target_link_libraries(aero-settings Qt6::Core Qt6::Gui Qt6::Widgets )
target_link_libraries(aero-settings KF6::I18n KF6::KCMUtils KF6::CoreAddons)

set_target_properties(aero-settings PROPERTIES OUTPUT_NAME aero-settings${QT_MAJOR_VERSION})

install(TARGETS aero-settings ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})

# icon
ecm_install_icons(ICONS sc-apps-aero-settings.svgz
    DESTINATION ${KDE_INSTALL_ICONDIR}
    THEME hicolor )


