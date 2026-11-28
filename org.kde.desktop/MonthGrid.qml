/*
    SPDX-FileCopyrightText: 2022 The Qt Company Ltd.
    SPDX-FileCopyrightText: 2026 James Graham <james.h.graham@protonmail.com>

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only
*/

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Templates as T

import org.kde.kirigami.platform as Platform

T.AbstractMonthGrid {
    id: root

    implicitWidth: Math.max(background ? background.implicitWidth : 0,
                            contentItem.implicitWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(background ? background.implicitHeight : 0,
                             contentItem.implicitHeight + topPadding + bottomPadding)
    spacing: 1

    delegate: QQC2.ItemDelegate {
        id: dayDelegate
        required property date date
        required property int day
        required property int month
        required property bool today

        leftPadding: Platform.Units.smallSpacing
        rightPadding: Platform.Units.smallSpacing
        topPadding: Platform.Units.smallSpacing
        bottomPadding: Platform.Units.smallSpacing
        leftInset: 1
        rightInset: 1
        topInset: 1
        bottomInset: 1

        enabled: dayDelegate.month === root.month
        highlighted: dayDelegate.today

        text: dayDelegate.day
        font: root.font

        onClicked: root.clicked(date)

        contentItem: Label {
            text: dayDelegate.text
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }

    contentItem: Grid {
        rows: 6
        columns: 7
        rowSpacing: root.spacing
        columnSpacing: root.spacing

        Repeater {
            model: root.source
            delegate: root.delegate
        }
    }
}
