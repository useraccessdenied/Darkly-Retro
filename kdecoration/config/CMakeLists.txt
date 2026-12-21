#####  config classes ææææææ

set(aerodecoration_config_SRCS
  ../aeroexceptionlist.cpp
    aeroconfigwidget.cpp
    aerodetectwidget.cpp
    aeroexceptiondialog.cpp
    aeroexceptionlistwidget.cpp
    aeroexceptionmodel.cpp
    aeroitemmodel.cpp
)
ki18n_wrap_ui(aerodecoration_config_SRCS
    ui/aeroconfigurationui.ui
    ui/aerodetectwidget.ui
    ui/aeroexceptiondialog.ui
    ui/aeroexceptionlistwidget.ui
)

kcoreaddons_add_plugin(kcm_aerodecoration SOURCES kcm_aerodecoration.cpp ${aerodecoration_config_SRCS} INSTALL_NAMESPACE "${KDECORATION_KCM_PLUGIN_DIR}")
kconfig_add_kcfg_files(kcm_aerodecoration ../aerosettings.kcfgc)
target_include_directories(kcm_aerodecoration PRIVATE ${CMAKE_SOURCE_DIR}/kdecoration ${CMAKE_BINARY_DIR}/kdecoration/)
target_link_libraries(kcm_aerodecoration
     PUBLIC
        Qt6::Core
        Qt6::Gui
        Qt6::DBus
        KDecoration3::KDecoration
     PRIVATE
        KF6::CoreAddons
        KF6::ConfigWidgets
        KF6::GuiAddons
        KF6::I18n
        KF6::IconThemes
        KF6::WindowSystem
        KF6::KCMUtils
)
kcmutils_generate_desktop_file(kcm_aerodecoration)
