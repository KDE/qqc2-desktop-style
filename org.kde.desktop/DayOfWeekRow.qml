/*
    SPDX-FileCopyrightText: 2022 The Qt Company Ltd.
    SPDX-FileCopyrightText: 2026 James Graham <james.h.graham@protonmail.com>

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only
*/

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Templates as T

import org.kde.kirigami.platform as Platform

T.AbstractDayOfWeekRow {
    id: root

    implicitWidth: Math.max(background ? background.implicitWidth : 0,
                            contentItem.implicitWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(background ? background.implicitHeight : 0,
                             contentItem.implicitHeight + topPadding + bottomPadding)
    spacing: 1
    verticalPadding: Platform.Units.smallSpacing

    delegate: Label {
        required property string shortName
        text: shortName
        font.weight: Font.DemiBold
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    contentItem: Row {
        spacing: root.spacing
        Repeater {
            model: root.source
            delegate: root.delegate
        }
    }
}
