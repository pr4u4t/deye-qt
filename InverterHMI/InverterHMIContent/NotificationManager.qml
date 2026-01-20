import QtQuick
import QtQuick.Controls

Item {
    id: manager
    width: 300
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 16

    property int spacing: 8

    Column {
        id: notificationColumn
        spacing: manager.spacing
        anchors.right: parent.right
        width: parent.width
    }

    function show(message, duration, level) {
        const comp = Qt.createComponent("NotificationItem.qml")
        if (comp.status === Component.Ready) {
            const note = comp.createObject(notificationColumn, {
                message: message,
                duration: duration || 3000,
                level: level || "info"
            })
        } else {
            console.error("Failed to load NotificationItem:", comp.errorString())
        }
    }
}

