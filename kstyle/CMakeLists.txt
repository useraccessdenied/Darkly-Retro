################# includes #################
include_directories(
    animations
    debug
    ${CMAKE_SOURCE_DIR}/libmojavecommon
    ${CMAKE_BINARY_DIR}/libmojavecommon
)

################# configuration #################
configure_file(config-mojave.h.cmake ${CMAKE_CURRENT_BINARY_DIR}/config-mojave.h)

########### next target ###############
set(mojave_PART_SRCS
    animations/mojaveanimation.cpp
    animations/mojaveanimations.cpp
    animations/mojaveanimationdata.cpp
    animations/mojavebaseengine.cpp
    animations/mojavebusyindicatordata.cpp
    animations/mojavebusyindicatorengine.cpp
    animations/mojavedialdata.cpp
    animations/mojavedialengine.cpp
    animations/mojaveenabledata.cpp
    animations/mojavegenericdata.cpp
    animations/mojaveheaderviewdata.cpp
    animations/mojaveheaderviewengine.cpp
    animations/mojavescrollbardata.cpp
    animations/mojavescrollbarengine.cpp
    animations/mojavespinboxengine.cpp
    animations/mojavespinboxdata.cpp
    animations/mojavestackedwidgetdata.cpp
    animations/mojavestackedwidgetengine.cpp
    animations/mojavetabbarengine.cpp
    animations/mojavetabbardata.cpp
    animations/mojavetoolboxengine.cpp
    animations/mojavetransitiondata.cpp
    animations/mojavetransitionwidget.cpp
    animations/mojavewidgetstateengine.cpp
    animations/mojavewidgetstatedata.cpp
    debug/mojavewidgetexplorer.cpp
    mojaveaddeventfilter.cpp
    mojaveblurhelper.cpp
    mojaveframeshadow.cpp
    mojavehelper.cpp
    mojavemdiwindowshadow.cpp
    mojavemnemonics.cpp
    mojavepropertynames.cpp
    mojaveshadowhelper.cpp
    mojavesplitterproxy.cpp
    mojavestyle.cpp
    mojavestyleplugin.cpp
    mojavetileset.cpp
    mojavewindowmanager.cpp
    mojavetoolsareamanager.cpp
)

kconfig_add_kcfg_files(mojave_PART_SRCS ../kdecoration/mojavesettings.kcfgc)
kconfig_add_kcfg_files(mojave_PART_SRCS mojavestyleconfigdata.kcfgc)

add_library(mojave${QT_MAJOR_VERSION} MODULE ${mojave_PART_SRCS})

################# find Qt modules #################
if(QT_MAJOR_VERSION EQUAL 6)
    find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Quick QuickWidgets)
else()
    find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Quick QuickWidgets)
endif()

################# link Qt libraries #################
target_link_libraries(mojave${QT_MAJOR_VERSION}
    PRIVATE
    Qt${QT_MAJOR_VERSION}::Core
    Qt${QT_MAJOR_VERSION}::Gui
    Qt${QT_MAJOR_VERSION}::Widgets
    Qt${QT_MAJOR_VERSION}::DBus
    Qt${QT_MAJOR_VERSION}::Quick
)

if( MOJAVE_HAVE_QTQUICK )
    target_link_libraries(mojave${QT_MAJOR_VERSION}
        PRIVATE
            Qt${QT_MAJOR_VERSION}::QuickWidgets
            KF${QT_MAJOR_VERSION}::CoreAddons
    )
endif()

################# link KDE Frameworks #################
target_link_libraries(mojave${QT_MAJOR_VERSION}
    PRIVATE
    KF${QT_MAJOR_VERSION}::CoreAddons
    KF${QT_MAJOR_VERSION}::ConfigCore
    KF${QT_MAJOR_VERSION}::ConfigGui
    KF${QT_MAJOR_VERSION}::GuiAddons
    KF${QT_MAJOR_VERSION}::IconThemes
    KF${QT_MAJOR_VERSION}::WindowSystem
)

if(QT_MAJOR_VERSION STREQUAL "5")
    target_link_libraries(mojave${QT_MAJOR_VERSION} PRIVATE KF5::ConfigWidgets)
    if(MOJAVE_HAVE_QTQUICK)
        target_link_libraries(mojave${QT_MAJOR_VERSION} PRIVATE KF5::Kirigami2)
    endif()
else()
    target_link_libraries(mojave${QT_MAJOR_VERSION} PRIVATE KF6::ColorScheme)
    if(MOJAVE_HAVE_QTQUICK)
        target_link_libraries(mojave${QT_MAJOR_VERSION} PRIVATE KF6::KirigamiPlatform)
    endif()
endif()

################# link internal library #################
target_link_libraries(mojave${QT_MAJOR_VERSION} PRIVATE mojavecommon${QT_MAJOR_VERSION})

################# KDE style integration #################
if(KF${QT_MAJOR_VERSION}FrameworkIntegration_FOUND)
    target_link_libraries(mojave${QT_MAJOR_VERSION} PRIVATE KF${QT_MAJOR_VERSION}::Style)
endif()

if (WIN32)
    # As stated in https://docs.microsoft.com/en-us/cpp/c-runtime-library/math-constants M_PI only gets defined
    # when if _USE_MATH_DEFINES is defined
    target_compile_definitions(mojave${QT_MAJOR_VERSION} PRIVATE _USE_MATH_DEFINES _BSD_SOURCE)
endif()


########### install files ###############
if (FOR_FLATPAK)
    set(LIB_TARGET ${QT_PLUGINS_DIR}/styles/)
else()
    set(LIB_TARGET ${KDE_INSTALL_QTPLUGINDIR}/styles/)
endif()
install(TARGETS mojave${QT_MAJOR_VERSION} DESTINATION ${LIB_TARGET})

if (NOT FOR_FLATPAK)
    install(FILES mojave.themerc  DESTINATION  ${KDE_INSTALL_DATADIR}/kstyle/themes)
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
