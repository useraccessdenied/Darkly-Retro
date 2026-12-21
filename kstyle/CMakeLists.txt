################# includes #################
include_directories(
    animations
    debug
    ${CMAKE_SOURCE_DIR}/libaerocommon
    ${CMAKE_BINARY_DIR}/libaerocommon
)

################# configuration #################
configure_file(config-aero.h.cmake ${CMAKE_CURRENT_BINARY_DIR}/config-aero.h)

########### next target ###############
set(aero_PART_SRCS
    animations/aeroanimation.cpp
    animations/aeroanimations.cpp
    animations/aeroanimationdata.cpp
    animations/aerobaseengine.cpp
    animations/aerobusyindicatordata.cpp
    animations/aerobusyindicatorengine.cpp
    animations/aerodialdata.cpp
    animations/aerodialengine.cpp
    animations/aeroenabledata.cpp
    animations/aerogenericdata.cpp
    animations/aeroheaderviewdata.cpp
    animations/aeroheaderviewengine.cpp
    animations/aeroscrollbardata.cpp
    animations/aeroscrollbarengine.cpp
    animations/aerospinboxengine.cpp
    animations/aerospinboxdata.cpp
    animations/aerostackedwidgetdata.cpp
    animations/aerostackedwidgetengine.cpp
    animations/aerotabbarengine.cpp
    animations/aerotabbardata.cpp
    animations/aerotoolboxengine.cpp
    animations/aerotransitiondata.cpp
    animations/aerotransitionwidget.cpp
    animations/aerowidgetstateengine.cpp
    animations/aerowidgetstatedata.cpp
    debug/aerowidgetexplorer.cpp
    aeroaddeventfilter.cpp
    aeroblurhelper.cpp
    aeroframeshadow.cpp
    aerohelper.cpp
    aeromdiwindowshadow.cpp
    aeromnemonics.cpp
    aeropropertynames.cpp
    aeroshadowhelper.cpp
    aerosplitterproxy.cpp
    aerostyle.cpp
    aerostyleplugin.cpp
    aerotileset.cpp
    aerowindowmanager.cpp
    aerotoolsareamanager.cpp
)

kconfig_add_kcfg_files(aero_PART_SRCS ../kdecoration/aerosettings.kcfgc)
kconfig_add_kcfg_files(aero_PART_SRCS aerostyleconfigdata.kcfgc)

add_library(aero${QT_MAJOR_VERSION} MODULE ${aero_PART_SRCS})

################# find Qt modules #################
if(QT_MAJOR_VERSION EQUAL 6)
    find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Quick QuickWidgets)
else()
    find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Quick QuickWidgets)
endif()

################# link Qt libraries #################
target_link_libraries(aero${QT_MAJOR_VERSION}
    PRIVATE
    Qt${QT_MAJOR_VERSION}::Core
    Qt${QT_MAJOR_VERSION}::Gui
    Qt${QT_MAJOR_VERSION}::Widgets
    Qt${QT_MAJOR_VERSION}::DBus
    Qt${QT_MAJOR_VERSION}::Quick
)

if( AERO_HAVE_QTQUICK )
    target_link_libraries(aero${QT_MAJOR_VERSION}
        PRIVATE
            Qt${QT_MAJOR_VERSION}::QuickWidgets
            KF${QT_MAJOR_VERSION}::CoreAddons
    )
endif()

################# link KDE Frameworks #################
target_link_libraries(aero${QT_MAJOR_VERSION}
    PRIVATE
    KF${QT_MAJOR_VERSION}::CoreAddons
    KF${QT_MAJOR_VERSION}::ConfigCore
    KF${QT_MAJOR_VERSION}::ConfigGui
    KF${QT_MAJOR_VERSION}::GuiAddons
    KF${QT_MAJOR_VERSION}::IconThemes
    KF${QT_MAJOR_VERSION}::WindowSystem
)

if(QT_MAJOR_VERSION STREQUAL "5")
    target_link_libraries(aero${QT_MAJOR_VERSION} PRIVATE KF5::ConfigWidgets)
    if(AERO_HAVE_QTQUICK)
        target_link_libraries(aero${QT_MAJOR_VERSION} PRIVATE KF5::Kirigami2)
    endif()
else()
    target_link_libraries(aero${QT_MAJOR_VERSION} PRIVATE KF6::ColorScheme)
    if(AERO_HAVE_QTQUICK)
        target_link_libraries(aero${QT_MAJOR_VERSION} PRIVATE KF6::KirigamiPlatform)
    endif()
endif()

################# link internal library #################
target_link_libraries(aero${QT_MAJOR_VERSION} PRIVATE aerocommon${QT_MAJOR_VERSION})

################# KDE style integration #################
if(KF${QT_MAJOR_VERSION}FrameworkIntegration_FOUND)
    target_link_libraries(aero${QT_MAJOR_VERSION} PRIVATE KF${QT_MAJOR_VERSION}::Style)
endif()

if (WIN32)
    # As stated in https://docs.microsoft.com/en-us/cpp/c-runtime-library/math-constants M_PI only gets defined
    # when if _USE_MATH_DEFINES is defined
    target_compile_definitions(aero${QT_MAJOR_VERSION} PRIVATE _USE_MATH_DEFINES _BSD_SOURCE)
endif()


########### install files ###############
if (FOR_FLATPAK)
    set(LIB_TARGET ${QT_PLUGINS_DIR}/styles/)
else()
    set(LIB_TARGET ${KDE_INSTALL_QTPLUGINDIR}/styles/)
endif()
install(TARGETS aero${QT_MAJOR_VERSION} DESTINATION ${LIB_TARGET})

if (NOT FOR_FLATPAK)
    install(FILES aero.themerc  DESTINATION  ${KDE_INSTALL_DATADIR}/kstyle/themes)
endif()

########### subdirectories ###############

if (QT_MAJOR_VERSION EQUAL "6" AND TARGET "KF6::KCMUtils" AND NOT FOR_FLATPAK)
    add_subdirectory(config)
endif()

########### tests ###############
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
