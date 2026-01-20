import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Controls.Material

RowLayout {
    id: root

    // Public properties
    property int status: StatusIndicator.Connecting  // Default status
    property int componentSpacing: 8

    // Status enum
    enum Status {
        Disconnected,
        Connecting,
        Connected
    }

    // Private properties for internal logic
    readonly property color statusColor: {
        switch(status) {
            case StatusIndicator.Connected: return Material.color(Material.Green)
            case StatusIndicator.Disconnected: return Material.color(Material.Red)
            case StatusIndicator.Connecting:
            default: return Material.color(Material.Orange)
        }
    }

    readonly property string statusText: {
        switch(status) {
            case StatusIndicator.Connected: return "Connected"
            case StatusIndicator.Disconnected: return "Disconnected"
            case StatusIndicator.Connecting:
            default: return "Connecting"
        }
    }

    // Default properties
    spacing: componentSpacing
    Layout.alignment: Qt.AlignVCenter

    // Status indicator dot
    Label {
        id: statusDot
        text: "●"
        color: root.statusColor
        font.pixelSize: 20
        Layout.alignment: Qt.AlignVCenter

        // Optional: Add subtle animation for connecting state
        SequentialAnimation {
            running: root.status === StatusIndicator.Connecting
            loops: Animation.Infinite
            PropertyAnimation {
                target: statusDot
                property: "opacity"
                from: 1.0
                to: 0.3
                duration: 800
                easing.type: Easing.InOutQuad
            }
            PropertyAnimation {
                target: statusDot
                property: "opacity"
                from: 0.3
                to: 1.0
                duration: 800
                easing.type: Easing.InOutQuad
            }
        }
    }

    // Status text label
    Label {
        text: "Status: " + root.statusText
        color: Material.foreground
        font.pixelSize: 12
        Layout.alignment: Qt.AlignVCenter
    }
}
