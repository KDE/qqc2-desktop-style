/*
    SPDX-FileCopyrightText: 2026 Carl Schwan <carl@carlschwan.eu>

    SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "windowexposure.h"

#include <QEvent>
#include <QQmlInfo>
#include <QQuickItem>

WindowExposure::WindowExposure(QObject *parent)
    : QObject(parent)
{
    const auto item = qobject_cast<QQuickItem *>(parent);
    if (!item) {
        qmlWarning(parent) << "WindowExposure can only be attached to an Item";
        return;
    }
    connect(item, &QQuickItem::windowChanged, this, &WindowExposure::setWindow);
    setWindow(item->window());
}

bool WindowExposure::isExposed() const
{
    return m_exposed;
}

WindowExposure *WindowExposure::qmlAttachedProperties(QObject *object)
{
    return new WindowExposure(object);
}

bool WindowExposure::eventFilter(QObject *watched, QEvent *event)
{
    // QWindow has no signal for this. The window already has its new state when it gets the event.
    if (event->type() == QEvent::Expose) {
        update();
    }
    return QObject::eventFilter(watched, event);
}

void WindowExposure::setWindow(QQuickWindow *window)
{
    if (m_window) {
        m_window->removeEventFilter(this);
        disconnect(m_window, nullptr, this, nullptr);
    }
    m_window = window;
    if (m_window) {
        m_window->installEventFilter(this);
        connect(m_window, &QWindow::visibilityChanged, this, &WindowExposure::update);
    }
    update();
}

void WindowExposure::update()
{
    // The offscreen window of a QQuickWidget has no platform window: it is never exposed and only sets its visibility
    const bool exposed = m_window && m_window->visibility() != QWindow::Hidden && (m_window->isExposed() || !m_window->handle());
    if (m_exposed == exposed) {
        return;
    }
    m_exposed = exposed;
    Q_EMIT exposedChanged();
}

#include "moc_windowexposure.cpp"
