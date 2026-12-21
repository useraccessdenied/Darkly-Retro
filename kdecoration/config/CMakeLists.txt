#####  config classes ææææææ

set(win10decoration_config_SRCS
  ../win10exceptionlist.cpp
    win10configwidget.cpp
    win10detectwidget.cpp
    win10exceptiondialog.cpp
    win10exceptionlistwidget.cpp
    win10exceptionmodel.cpp
    win10itemmodel.cpp
)
ki18n_wrap_ui(win10decoration_config_SRCS
    ui/win10configurationui.ui
    ui/win10detectwidget.ui
    ui/win10exceptiondialog.ui
    ui/win10exceptionlistwidget.ui
)

kcoreaddons_add_plugin(kcm_win10decoration SOURCES kcm_win10decoration.cpp ${win10decoration_config_SRCS} INSTALL_NAMESPACE "${KDECORATION_KCM_PLUGIN_DIR}")
kconfig_add_kcfg_files(kcm_win10decoration ../win10settings.kcfgc)
target_include_directories(kcm_win10decoration PRIVATE ${CMAKE_SOURCE_DIR}/kdecoration ${CMAKE_BINARY_DIR}/kdecoration/)
target_link_libraries(kcm_win10decoration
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
kcmutils_generate_desktop_file(kcm_win10decoration)
