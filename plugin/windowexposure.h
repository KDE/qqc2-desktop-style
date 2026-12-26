/*
    SPDX-FileCopyrightText: 2026 Carl Schwan <carl@carlschwan.eu>

    SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include <QObject>
#include <QPointer>
#include <QQuickWindow>
#include <qqmlregistration.h>

/*!
 * Attached to an item, tells whether its window is exposed, so that infinite animations can stop
 * when nobody sees them. Without an exposed window, Qt advances them with a timer.
 *
 * Unlike Window.visibility, this also covers windows minimized on Wayland.
 */
class WindowExposure : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Only available as an attached property")
    QML_ATTACHED(WindowExposure)

    Q_PROPERTY(bool exposed READ isExposed NOTIFY exposedChanged FINAL)

public:
    explicit WindowExposure(QObject *parent);

    [[nodiscard]] bool isExposed() const;

    static WindowExposure *qmlAttachedProperties(QObject *object);

    bool eventFilter(QObject *watched, QEvent *event) override;

Q_SIGNALS:
    void exposedChanged();

private:
    void setWindow(QQuickWindow *window);
    void update();

    QPointer<QQuickWindow> m_window;
    bool m_exposed = false;
};
