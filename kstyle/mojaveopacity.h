// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef mojaveopacity_h
#define mojaveopacity_h

#include "mojavestyleconfigdata.h"

#include <QWidget>

namespace Mojave
{
//* opacity (0-100) to paint a translucent area of widget's window with:
//* fully opaque while the window is inactive, if OpaqueInactiveWindows is set
inline int effectiveOpacity(int opacity, const QWidget *widget)
{
    return StyleConfigData::opaqueInactiveWindows() && widget && !widget->isActiveWindow() ? 100 : opacity;
}
}

#endif
